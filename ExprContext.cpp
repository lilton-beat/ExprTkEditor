// ExprContext.cpp
// Implementation methods for the expression editor
// Copyright 2026 Derek Birnie

#include "ExprContext.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <limits>
#include <set>
#include <sstream>
#include <system_error>
#include <utility>

namespace fs = std::filesystem;

// ---------------------------------------------------------------------------
// Internal ExprTk user function
// ---------------------------------------------------------------------------

class ExprContext::UserFunction : public exprtk::ivararg_function<double>
{
  public:
    UserFunction(const std::string &name,
        const std::vector<std::string> &parameters, const std::string &body,
        exprtk::symbol_table<double> &globalSymbols,
        exprtk::symbol_table<double> &functionSymbols) :
        m_name(name),
        m_parameters(parameters), m_body(body), m_globalSymbols(globalSymbols),
        m_functionSymbols(functionSymbols),
        m_parameterValues(parameters.size(), 0.0), m_evaluationDepth(0),
        m_maxEvaluationDepth(100)
    {
        for (std::size_t index = 0; index < m_parameters.size(); ++index) {
            m_localSymbols.add_variable(
                m_parameters[index], m_parameterValues[index]);
        }
    }

    bool compile(std::string &errorMessage)
    {
        m_expression = exprtk::expression<double>();

        // Register local symbols first so that a parameter can take
        // precedence over a global symbol with the same name.
        m_expression.register_symbol_table(m_localSymbols);

        m_expression.register_symbol_table(m_globalSymbols);

        m_expression.register_symbol_table(m_functionSymbols);

        exprtk::parser<double> parser;

        if (!parser.compile(m_body, m_expression)) {
            errorMessage = parser.error();

            return false;
        }

        errorMessage.clear();

        return true;
    }

    double operator()(const std::vector<double> &arguments) override
    {
        m_runtimeError.clear();

        if (arguments.size() != m_parameterValues.size()) {
            m_runtimeError = "Function '" + m_name + "' expects " +
                             std::to_string(m_parameterValues.size()) +
                             " arguments, got " +
                             std::to_string(arguments.size());

            return std::numeric_limits<double>::quiet_NaN();
        }

        if (m_evaluationDepth >= m_maxEvaluationDepth) {
            m_runtimeError = "Maximum evaluation depth exceeded in "
                             "function '" +
                             m_name + "'.";

            return std::numeric_limits<double>::quiet_NaN();
        }

        ++m_evaluationDepth;

        for (std::size_t index = 0; index < arguments.size(); ++index) {
            m_parameterValues[index] = arguments[index];
        }

        const double result = m_expression.value();

        --m_evaluationDepth;

        return result;
    }

    std::string takeRuntimeError()
    {
        std::string error = m_runtimeError;

        m_runtimeError.clear();

        return error;
    }
  private:
    std::string m_name;

    std::vector<std::string> m_parameters;

    std::string m_body;

    std::vector<double> m_parameterValues;

    exprtk::symbol_table<double> m_localSymbols;

    exprtk::expression<double> m_expression;

    exprtk::symbol_table<double> &m_globalSymbols;

    exprtk::symbol_table<double> &m_functionSymbols;

    std::string m_runtimeError;

    std::size_t m_evaluationDepth;

    std::size_t m_maxEvaluationDepth;
};

// ---------------------------------------------------------------------------
// Constructor and destructor
// ---------------------------------------------------------------------------

ExprContext::ExprContext(const std::string &directory) :
    m_directory(directory), m_compiledValid(false)
{
    std::error_code errorCode;

    if (!fs::exists(m_directory, errorCode)) {
        fs::create_directories(m_directory, errorCode);
    }

    if (errorCode) {
        m_lastError =
            "Unable to create function directory: " + errorCode.message();

        return;
    }

    m_symbolTable.add_constants();
}

ExprContext::~ExprContext()
{
    // Destruction order is also important:
    //
    // 1. Prepared expressions.
    // 2. UserFunction objects.
    // 3. Function symbol table.
    // 4. Main symbol table.
    //
    // The member declaration order in the header provides this
    // reverse destruction order automatically.
}

// ---------------------------------------------------------------------------
// Scalar variables
// ---------------------------------------------------------------------------

bool ExprContext::addVariable(const std::string &name, double initialValue)
{
    m_lastError.clear();

    if (!isIdentifier(name)) {
        m_lastError = "Invalid variable name: " + name;

        return false;
    }

    if (functionNameAlreadyUsed(name)) {
        m_lastError = "Variable conflicts with an existing function: " + name;

        return false;
    }

    if (m_variableValues.find(name) != m_variableValues.end()) {
        m_lastError = "Variable already exists: " + name;

        return false;
    }

    const auto inserted = m_variableValues.emplace(name, initialValue);

    if (!inserted.second) {
        m_lastError = "Failed to store variable: " + name;

        return false;
    }

    double &storedValue = inserted.first->second;

    if (!m_symbolTable.add_variable(name, storedValue)) {
        m_variableValues.erase(inserted.first);

        m_lastError = "ExprTk rejected variable: " + name;

        return false;
    }

    clearPreparedExpressions();

    return true;
}

bool ExprContext::setVariable(const std::string &name, double value)
{
    m_lastError.clear();

    const auto iterator = m_variableValues.find(name);

    if (iterator == m_variableValues.end()) {
        m_lastError = "Variable not found: " + name;

        return false;
    }

    iterator->second = value;

    return true;
}

bool ExprContext::setVariableValue(const std::string &name, double value)
{
    return setVariable(name, value);
}

// ---------------------------------------------------------------------------
// Arrays / vectors
// ---------------------------------------------------------------------------

bool ExprContext::addArray(const std::string &name, std::size_t size)
{
    m_lastError.clear();

    if (!isIdentifier(name)) {
        m_lastError = "Invalid array name: " + name;

        return false;
    }

    if (size == 0) {
        m_lastError = "Array size must be positive.";

        return false;
    }

    if (functionNameAlreadyUsed(name)) {
        m_lastError = "Array conflicts with an existing function: " + name;

        return false;
    }

    if (m_arrayValues.find(name) != m_arrayValues.end()) {
        m_lastError = "Array already exists: " + name;

        return false;
    }

    auto inserted = m_arrayValues.emplace(name, std::vector<double>(size, 0.0));

    if (!inserted.second) {
        m_lastError = "Failed to create array: " + name;

        return false;
    }

    std::vector<double> &storedArray = inserted.first->second;

    if (!m_symbolTable.add_vector(name, storedArray)) {
        m_arrayValues.erase(inserted.first);

        m_lastError = "ExprTk rejected array: " + name;

        return false;
    }

    clearPreparedExpressions();

    return true;
}

std::vector<double>* ExprContext::getArray(const std::string &name)
{
    const auto iterator = m_arrayValues.find(name);

    if (iterator == m_arrayValues.end()) {
        return nullptr;
    }

    return &iterator->second;
}

const std::vector<double>* ExprContext::getArray(const std::string &name) const
{
    const auto iterator = m_arrayValues.find(name);

    if (iterator == m_arrayValues.end()) {
        return nullptr;
    }

    return &iterator->second;
}

bool ExprContext::setArrayValue(
    const std::string &name, std::size_t index, double value)
{
    m_lastError.clear();

    std::vector<double>* array = getArray(name);

    if (array == nullptr) {
        m_lastError = "Array not found: " + name;

        return false;
    }

    if (index >= array->size()) {
        m_lastError = "Array index out of range: " + name;

        return false;
    }

    (*array)[index] = value;

    return true;
}

// ---------------------------------------------------------------------------
// Compile arbitrary application expression
// ---------------------------------------------------------------------------

bool ExprContext::compileText(const std::string &text, Expression &expression)
{
    m_lastError.clear();

    if (text.empty()) {
        m_lastError = "Expression is empty.";

        return false;
    }

    expression = Expression();

    expression.register_symbol_table(m_symbolTable);

    expression.register_symbol_table(m_functionSymbolTable);

    Parser parser;

    if (!parser.compile(text, expression)) {
        m_lastError = parser.error();

        return false;
    }

    return true;
}

// ---------------------------------------------------------------------------
// Compile all user-defined functions
// ---------------------------------------------------------------------------

bool ExprContext::compileAll()
{
    m_lastError.clear();
    m_compiledValid = false;

    // Compiled expressions refer to the existing function objects.
    // Destroy them before rebuilding the function symbol table.
    clearPreparedExpressions();

    m_userFunctions.clear();
    m_functions.clear();

    m_functionSymbolTable = exprtk::symbol_table<double>();

    if (!fs::exists(m_directory)) {
        std::error_code errorCode;

        fs::create_directories(m_directory, errorCode);

        if (errorCode) {
            m_lastError =
                "Unable to create function directory: " + errorCode.message();

            return false;
        }
    }

    std::vector<fs::path> functionFiles;

    std::error_code iterationError;

    for (fs::directory_iterator iterator(m_directory, iterationError);
         iterator != fs::directory_iterator();
         iterator.increment(iterationError))
    {
        if (iterationError) {
            m_lastError = "Unable to enumerate function directory: " +
                          iterationError.message();

            return false;
        }

        const fs::path path = iterator->path();

        if (!fs::is_regular_file(path))
            continue;

        if (path.extension() != ".expr")
            continue;

        functionFiles.push_back(path);
    }

    std::sort(functionFiles.begin(), functionFiles.end());

    // ---------------------------------------------------------------
    // Pass 1: read, parse and register every function.
    // ---------------------------------------------------------------

    for (const fs::path &path : functionFiles) {
        std::string contents;
        std::string readError;

        if (!readFile(path, contents, readError)) {
            m_lastError = readError;

            return false;
        }

        FunctionDef definition;

        if (!parseFunctionDef(contents, definition)) {
            if (m_lastError.empty()) {
                m_lastError = "Invalid function definition in: " +
                              path.filename().string();
            }

            return false;
        }

        if (m_functions.find(definition.name) != m_functions.end()) {
            m_lastError = "Duplicate function name '" + definition.name +
                          "' in file: " + path.filename().string();

            return false;
        }

        if (m_variableValues.find(definition.name) != m_variableValues.end() ||
            m_arrayValues.find(definition.name) != m_arrayValues.end())
        {
            m_lastError =
                "Function name conflicts with an application symbol: " +
                definition.name;

            return false;
        }

        std::vector<std::string> parameters;

        if (!parseParameterNames(definition, parameters)) {
            return false;
        }

        m_functions.emplace(definition.name, definition);

        std::unique_ptr<UserFunction> function(new UserFunction(definition.name,
            parameters, definition.body, m_symbolTable, m_functionSymbolTable));

        if (!m_functionSymbolTable.add_function(definition.name, *function)) {
            m_lastError =
                "Failed to register function '" + definition.name + "'.";

            return false;
        }

        m_userFunctions.emplace(definition.name, std::move(function));
    }

    // ---------------------------------------------------------------
    // Pass 2: compile every function body.
    // ---------------------------------------------------------------

    for (auto &item : m_userFunctions) {
        std::string compileError;

        if (!item.second->compile(compileError)) {
            m_lastError = "Failed to compile function '" + item.first +
                          "': " + compileError;

            return false;
        }
    }

    m_compiledValid = true;

    return true;
}

// ---------------------------------------------------------------------------
// Prepare expression
// ---------------------------------------------------------------------------

bool ExprContext::prepareExpression(
    const std::string &expressionText, const std::string &key)
{
    m_lastError.clear();

    if (!m_compiledValid) {
        m_lastError = "compileAll() must be called before "
                      "prepareExpression().";

        return false;
    }

    if (expressionText.empty()) {
        m_lastError = "Expression is empty.";

        return false;
    }

    if (key.empty()) {
        m_lastError = "Prepared expression key is empty.";

        return false;
    }

    Expression expression;

    if (!compileText(expressionText, expression)) {
        return false;
    }

    m_preparedExpressions[key] = std::move(expression);

    return true;
}

// ---------------------------------------------------------------------------
// Remove prepared expression
// ---------------------------------------------------------------------------

bool ExprContext::removePreparedExpression(const std::string &key)
{
    m_lastError.clear();

    if (m_preparedExpressions.erase(key) == 0) {
        m_lastError = "Prepared expression not found: " + key;

        return false;
    }

    return true;
}

// ---------------------------------------------------------------------------
// Evaluate prepared expression
// ---------------------------------------------------------------------------

bool ExprContext::evaluatePrepared(const std::string &key, double &result)
{
    m_lastError.clear();

    const auto iterator = m_preparedExpressions.find(key);

    if (iterator == m_preparedExpressions.end()) {
        m_lastError = "Prepared expression not found: " + key;

        return false;
    }

    result = iterator->second.value();

    if (!collectFunctionRuntimeError())
        return false;

    if (!std::isfinite(result)) {
        m_lastError = "Expression returned a non-finite result.";

        return false;
    }

    return true;
}

// ---------------------------------------------------------------------------
// Convenience evaluator
// ---------------------------------------------------------------------------

bool ExprContext::evaluate(const std::string &expressionText, double &result)
{
    m_lastError.clear();

    auto iterator = m_preparedExpressions.find(expressionText);

    if (iterator == m_preparedExpressions.end()) {
        if (!prepareExpression(expressionText, expressionText)) {
            return false;
        }

        iterator = m_preparedExpressions.find(expressionText);

        if (iterator == m_preparedExpressions.end()) {
            m_lastError = "Prepared expression was not stored.";

            return false;
        }
    }

    result = iterator->second.value();

    if (!collectFunctionRuntimeError())
        return false;

    if (!std::isfinite(result)) {
        m_lastError = "Expression returned a non-finite result.";

        return false;
    }

    return true;
}

// ---------------------------------------------------------------------------
// Function list
// ---------------------------------------------------------------------------

std::vector<std::string> ExprContext::listFunctions() const
{
    std::vector<std::string> names;

    std::error_code errorCode;

    if (!fs::exists(m_directory, errorCode)) {
        return names;
    }

    for (fs::directory_iterator iterator(m_directory, errorCode);
         iterator != fs::directory_iterator(); iterator.increment(errorCode))
    {
        if (errorCode)
            break;

        const fs::path path = iterator->path();

        if (!fs::is_regular_file(path))
            continue;

        if (path.extension() != ".expr")
            continue;

        names.push_back(path.stem().string());
    }

    std::sort(names.begin(), names.end());

    return names;
}

std::vector<std::string> ExprContext::listExpressions() const
{
    return listFunctions();
}

// ---------------------------------------------------------------------------
// Save function definition
// ---------------------------------------------------------------------------

bool ExprContext::saveFunctionDef(
    const std::string &name, const std::string &params, const std::string &body)
{
    m_lastError.clear();

    if (!isSafeFileName(name)) {
        m_lastError = "Invalid function name: " + name;

        return false;
    }

    if (body.empty()) {
        m_lastError = "Function body is empty.";

        return false;
    }

    const std::string text =
        "Function " + name + "(" + params + ")\n{\n" + body + "\n}\n";

    FunctionDef definition;

    if (!parseFunctionDef(text, definition)) {
        if (m_lastError.empty()) {
            m_lastError = "Invalid function definition.";
        }

        return false;
    }

	return saveExpression(name, text);
}

// ---------------------------------------------------------------------------
// Save .expr file
// ---------------------------------------------------------------------------

bool ExprContext::saveExpression(
    const std::string &name, const std::string &text)
{
    m_lastError.clear();

    if (!isSafeFileName(name)) {
        m_lastError = "Invalid expression file name: " + name;
        return false;
    }

    if (text.empty()) {
        m_lastError = "Expression text is empty.";
        return false;
    }

    const fs::path targetPath = makePath(name);
    const fs::path temporaryPath = targetPath.string() + ".tmp";

    {
        std::ofstream file(
            temporaryPath,
            std::ios::out | std::ios::trunc | std::ios::binary);

        if (!file) {
            m_lastError =
                "Unable to create temporary file: " + temporaryPath.string();
            return false;
        }

        file << text;

        if (!file.good()) {
            m_lastError =
                "Unable to write function file: " + targetPath.string();
            return false;
        }
    }

    std::error_code errorCode;

    fs::remove(targetPath, errorCode);
    errorCode.clear();

    fs::rename(temporaryPath, targetPath, errorCode);

    if (errorCode) {
        m_lastError = "Unable to replace function file '" +
                      targetPath.string() + "': " + errorCode.message();
        return false;
    }

    m_compiledValid = false;
    clearPreparedExpressions();

    return true;
}

// ---------------------------------------------------------------------------
// Delete .expr file
// ---------------------------------------------------------------------------

bool ExprContext::deleteExpression(const std::string &name)
{
    m_lastError.clear();

    if (!isSafeFileName(name)) {
        m_lastError = "Invalid expression file name: " + name;

        return false;
    }

    const fs::path path = makePath(name);

    std::error_code errorCode;

    const bool removed = fs::remove(path, errorCode);

    if (errorCode) {
        m_lastError = "Unable to delete function file '" + path.string() +
                      "': " + errorCode.message();

        return false;
    }

    if (!removed) {
        m_lastError = "Function file not found: " + path.string();

        return false;
    }

    // The deletion is not active until compileAll() is called.
    m_compiledValid = false;
    clearPreparedExpressions();

    return true;
}

// ---------------------------------------------------------------------------
// Path and file helpers
// ---------------------------------------------------------------------------

fs::path ExprContext::makePath(const std::string &name) const
{
    return fs::path(m_directory) / (name + ".expr");
}

bool ExprContext::readFile(const fs::path &path, std::string &contents,
    std::string &errorMessage) const
{
    contents.clear();
    errorMessage.clear();

    std::ifstream file(path);

    if (!file) {
        errorMessage = "Unable to open file: " + path.string();

        return false;
    }

    contents.assign(
        std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());

    if (!file.good() && !file.eof()) {
        errorMessage = "Unable to read file: " + path.string();

        return false;
    }

    return true;
}

bool ExprContext::isIdentifier(const std::string &name) const
{
    if (name.empty())
        return false;

    const unsigned char first = static_cast<unsigned char>(name[0]);

    if (!std::isalpha(first) && name[0] != '_') {
        return false;
    }

    for (std::size_t index = 1; index < name.size(); ++index) {
        const unsigned char character = static_cast<unsigned char>(name[index]);

        if (!std::isalnum(character) && name[index] != '_') {
            return false;
        }
    }

    return true;
}

bool ExprContext::isSafeFileName(const std::string &name) const
{
    return isIdentifier(name);
}

bool ExprContext::functionNameAlreadyUsed(const std::string &name) const
{
    return m_functions.find(name) != m_functions.end() ||
           m_userFunctions.find(name) != m_userFunctions.end();
}

void ExprContext::clearPreparedExpressions()
{
    m_preparedExpressions.clear();
}

bool ExprContext::collectFunctionRuntimeError()
{
    for (auto &item : m_userFunctions) {
        const std::string error = item.second->takeRuntimeError();

        if (!error.empty()) {
            m_lastError = error;

            return false;
        }
    }

    return true;
}

// ---------------------------------------------------------------------------
// Function parameter parsing
// ---------------------------------------------------------------------------

bool ExprContext::parseParameterNames(
    const FunctionDef &definition, std::vector<std::string> &parameters)
{
    parameters.clear();

    std::set<std::string> uniqueParameters;

    std::istringstream stream(definition.params);

    std::string parameter;

    while (std::getline(stream, parameter, ',')) {
        const std::size_t first = parameter.find_first_not_of(" \t\r\n");

        const std::size_t last = parameter.find_last_not_of(" \t\r\n");

        if (first == std::string::npos) {
            m_lastError =
                "Empty parameter in function '" + definition.name + "'.";

            return false;
        }

        parameter = parameter.substr(first, last - first + 1);

        if (!isIdentifier(parameter)) {
            m_lastError = "Invalid parameter name '" + parameter +
                          "' in function '" + definition.name + "'.";

            return false;
        }

        if (!uniqueParameters.insert(parameter).second) {
            m_lastError = "Duplicate parameter name '" + parameter +
                          "' in function '" + definition.name + "'.";

            return false;
        }

        parameters.push_back(parameter);
    }

    return true;
}

bool ExprContext::parseFunctionDef(
    const std::string &text, ExprContext::FunctionDef &definition) const
{
    definition = ExprContext::FunctionDef();

    std::string source = text;

    const std::size_t first = source.find_first_not_of(" \t\r\n");

    if (first == std::string::npos)
        return false;

    const std::size_t last = source.find_last_not_of(" \t\r\n");

    source = source.substr(first, last - first + 1);

    const std::string keyword = "Function";

    if (source.size() < keyword.size())
        return false;

    if (source.compare(0, keyword.size(), keyword) != 0) {
        return false;
	}

        if (source.size() == keyword.size() ||
        !std::isspace(static_cast<unsigned char>(source[keyword.size()])))
    {
        return false;
	}

    std::size_t position = keyword.size();

    while (position < source.size() &&
           std::isspace(static_cast<unsigned char>(source[position])))
    {
        ++position;
    }

    const std::size_t nameStart = position;

    while (position < source.size() &&
           (std::isalnum(static_cast<unsigned char>(source[position])) ||
               source[position] == '_'))
    {
        ++position;
    }

    if (position == nameStart)
        return false;

    definition.name = source.substr(nameStart, position - nameStart);

    if (!isIdentifier(definition.name)) {
        return false;
    }

    while (position < source.size() &&
           std::isspace(static_cast<unsigned char>(source[position])))
    {
        ++position;
    }

    if (position >= source.size() || source[position] != '(') {
        return false;
    }

    const std::size_t openParenthesis = position;

    const std::size_t closeParenthesis = source.find(')', openParenthesis + 1);

    if (closeParenthesis == std::string::npos)
        return false;

    definition.params = source.substr(
        openParenthesis + 1, closeParenthesis - openParenthesis - 1);

    position = closeParenthesis + 1;

    while (position < source.size() &&
           std::isspace(static_cast<unsigned char>(source[position])))
    {
        ++position;
    }

    if (position >= source.size() || source[position] != '{') {
        return false;
    }

    const std::size_t openBrace = position;

    const std::size_t closeBrace = source.find_last_of('}');

    if (closeBrace == std::string::npos || closeBrace <= openBrace) {
        return false;
    }

    for (std::size_t index = closeBrace + 1; index < source.size(); ++index) {
        if (!std::isspace(static_cast<unsigned char>(source[index]))) {
            return false;
        }
    }

    definition.body = source.substr(openBrace + 1, closeBrace - openBrace - 1);

    if (definition.body.empty())
        return false;

    return true;
}

bool ExprContext::prepareExpressions(
    const std::vector<std::string> &expressionTexts)
{
    m_preparedKeys.clear();
    clearPreparedExpressions();

    for (size_t i = 0; i < expressionTexts.size(); ++i) {
        std::string key = "expr_" + std::to_string(i);
        if (!prepareExpression(expressionTexts[i], key)) {
            return false; // Error message already set by prepareExpression()
        }
        m_preparedKeys.push_back(key);
    }

    return true;
}

bool ExprContext::evaluateAllPrepared(std::vector<double> &results)
{
    results.clear();
    results.reserve(m_preparedKeys.size());

    for (const auto &key : m_preparedKeys) {
        double value;
        if (!evaluatePrepared(key, value)) {
            return false;
        }
        results.push_back(value);
    }

    return true;
}

// ---------------------------------------------------------------------------
// Check expression syntax (validate without storing)
// ---------------------------------------------------------------------------

std::string ExprContext::checkExpression(
    const std::string& expressionText)
{
    m_lastError.clear();

    if (!m_compiledValid)
    {
        return "compileAll() must be called before checkExpression().";
    }

    if (expressionText.empty())
    {
        return "Expression is empty.";
    }

    // Create a temporary expression just for syntax checking
    Expression tempExpr;

    if (!compileText(expressionText, tempExpr))
    {
        // m_lastError was set by compileText()
        return m_lastError;
    }

    // Success - return empty string
    return "";
}

