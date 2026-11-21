#ifndef ExprContextH
#define ExprContextH

#include <cstddef>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "exprtk.hpp"

class ExprContext
{
  public:
    struct FunctionDef
    {
        std::string name;
        std::string params;
        std::string body;
    };
  public:
    // ExprContext is not thread-safe or re-entrant.
    explicit ExprContext(const std::string &directory);

    ~ExprContext();

    ExprContext(const ExprContext &) = delete;
    ExprContext &operator=(const ExprContext &) = delete;

    // ---------------------------------------------------------------
    // Scalar variables
    // ---------------------------------------------------------------

    bool addVariable(const std::string &name, double initialValue = 0.0);

    bool setVariable(const std::string &name, double value);

    bool setVariableValue(const std::string &name, double value);

    // ---------------------------------------------------------------
    // Named arrays/vectors
    // ---------------------------------------------------------------

    bool addArray(const std::string &name, std::size_t size);

    std::vector<double>* getArray(const std::string &name);

    const std::vector<double>* getArray(const std::string &name) const;

    bool setArrayValue(
        const std::string &name, std::size_t index, double value);

    // ---------------------------------------------------------------
    // User function library
    // ---------------------------------------------------------------

    bool compileAll();

    // ---------------------------------------------------------------
    // Prepared expressions
    // ---------------------------------------------------------------

    bool prepareExpression(
        const std::string &expressionText, const std::string &key);

    bool removePreparedExpression(const std::string &key);

    bool evaluatePrepared(const std::string &key, double &result);

    bool evaluate(const std::string &expressionText, double &result);

    // Add these to the public section of ExprContext, after prepareExpression()

    // Prepare multiple expressions for batch evaluation
    bool prepareExpressions(const std::vector<std::string> &expressionTexts);

    // Get all prepared expression keys (in order)
    const std::vector<std::string> &getPreparedExpressionKeys() const
    {
        return m_preparedKeys;
    }

    // Evaluate all prepared expressions and return results in order
    bool evaluateAllPrepared(std::vector<double> &results);

    // Syntax validation without storing
    std::string checkExpression(const std::string &expressionText);

    // ---------------------------------------------------------------
    // Function/file management
    // ---------------------------------------------------------------

    std::vector<std::string> listFunctions() const;

    // Compatibility method. Not deprecated while existing callers
    // still use it.
    std::vector<std::string> listExpressions() const;

    bool saveFunctionDef(const std::string &name, const std::string &params,
        const std::string &body);

    bool saveExpression(const std::string &name, const std::string &text);

    bool deleteExpression(const std::string &name);

    // ---------------------------------------------------------------
    // Diagnostics
    // ---------------------------------------------------------------

    const std::string &lastError() const
    {
        return m_lastError;
    }

    bool isCompiled() const
    {
        return m_compiledValid;
    }

    // ---------------------------------------------------------------
    // Symbol table
    // ---------------------------------------------------------------

    exprtk::symbol_table<double> &getSymbolTable()
    {
        return m_symbolTable;
    }

    const exprtk::symbol_table<double> &getSymbolTable() const
    {
        return m_symbolTable;
    }
  private:
    using Expression = exprtk::expression<double>;

    using Parser = exprtk::parser<double>;

    class UserFunction;
  private:
    bool compileText(const std::string &text, Expression &expression);

    bool parseFunctionDef(
        const std::string &text, FunctionDef &definition) const;

    bool parseParameterNames(
        const FunctionDef &definition, std::vector<std::string> &parameters);

    bool readFile(const std::filesystem::path &path, std::string &contents,
        std::string &errorMessage) const;

    std::filesystem::path makePath(const std::string &name) const;

    bool isIdentifier(const std::string &name) const;

    bool isSafeFileName(const std::string &name) const;

    bool functionNameAlreadyUsed(const std::string &name) const;

    void clearPreparedExpressions();

    bool collectFunctionRuntimeError();
  private:
    std::string m_directory;

    std::map<std::string, double> m_variableValues;

    std::map<std::string, std::vector<double> > m_arrayValues;

    exprtk::symbol_table<double> m_symbolTable;

    exprtk::symbol_table<double> m_functionSymbolTable;

    std::map<std::string, FunctionDef> m_functions;

    std::map<std::string, std::unique_ptr<UserFunction> > m_userFunctions;

    std::map<std::string, Expression> m_preparedExpressions;

    bool m_compiledValid;

    std::string m_lastError;

    std::vector<std::string>
        m_preparedKeys; // Track order of prepared expressions
};

#endif

