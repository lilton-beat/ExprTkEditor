# ExprTk Expression Editor

A small Windows desktop tool, built with **C++ Builder (VCL)**, for writing, saving and testing user-defined functions written in the [ExprTk](https://github.com/ArashPartow/exprtk) expression language.

It was created to support the **Weather Navigator** project, an add-in to Microsoft Project where expressions defining limiting environmental conditions are evaluated against wave and wind historical time series, producing working time calendars. Allocating these calendars to individual tasks allows the overall environmental impact on the schedule to be modelled. Weather Navigator is available in a separate repository.

The expression editor and its `ExprContext` engine are in effect general-purpose and can be used for any set of named numeric inputs.

## Features

- **Function library editor** – write functions in a multi-line editor and save each one as its own `.expr` file.
- **Live compilation** – the whole function library is recompiled each time you save or delete a function, with compiler errors shown immediately.
- **Instant testing** – type any ExprTk expression (including calls to your saved functions) and press **Enter** or the Test button to evaluate it.
- **Editable test inputs** – a grid lets you set the six input variables used when testing.
- **Function browser** – a list of every saved function; double-click one to load it into the editor.
- **Delete with confirmation** – remove a function and its file, with the library rebuilt afterwards.
- **Built-in user guide** – an RTF guide embedded as a resource, opened from the User Guide button.

## Built-in variables

These variables are registered with the expression context and are available to every function and test expression:

| Variable | Description |
|----------|-------------|
| `WaveH`  | Wave height |
| `WaveD`  | Wave direction |
| `WaveP`  | Wave period |
| `WindS`  | Wind speed |
| `WindD`  | Wind direction |
| `WindG`  | Wind gust |

A vector named `array` (100 elements, initialised to zero) is also registered for passing parameter sets, and the standard ExprTk constants (`pi`, `epsilon`, `inf`) are available.

> Units and conventions for each variable depend on how your host application supplies them.

## Writing a function

Each function lives in its own file, `<FunctionName>.expr`. A definition has a name, a comma-separated parameter list and a body in braces:

```
Function WaveSteepness(h, p)
{
    h / (1.56 * p * p)
}
```

You can then test it with an expression such as:

```
WaveSteepness(WaveH, WaveP)
```

Rules:

- The definition must start with the keyword `Function` (case-sensitive, capital F) followed by a name made of letters, digits and underscores (not starting with a digit).
- Parameters are unique identifiers separated by commas. A function may take no parameters.
- The body must not be empty and must be enclosed in `{ ... }`. It follows ExprTk syntax and its value is the function's result; see the [ExprTk documentation](https://www.partow.net/programming/exprtk/index.html) for the full language reference.
- A body can use the built-in variables, the `array` vector and any other saved function. A parameter takes precedence over a global variable with the same name.
- A function name must not clash with a variable, an array, or another function.
- Calling a function with the wrong number of arguments is a runtime error, and recursion is capped at a depth of 100.
- If an expression evaluates to a non-finite value (NaN or infinity), it is reported as an error rather than returned.

## Using the editor

1. **Browse** – saved functions appear in the list box. Double-click one to load it.
2. **Edit** – modify the definition in the main editor, or clear it and write a new one.
3. **Save** – validates the function name, writes the `.expr` file, recompiles everything and refreshes the list.
4. **Test** – enter values for the six variables in the grid, type an expression in the test box, then press **Enter** or click Test. The expression and its result appear in the output pane.
5. **Delete** – with a function loaded, click Delete and confirm. The file is removed and the library recompiled.

Compile and evaluation errors are written to the output pane.

> **Note:** the library is compiled as a whole. A saved function that fails to compile is still written to disk, and while any `.expr` file in the folder is invalid, the library cannot compile and test expressions will not run. Fix or delete the offending function to recover.

## Project structure

| File | Purpose |
|------|---------|
| `EditForm.cpp / .h` | Main form (`TExpressionEditorForm`): UI logic for editing, saving, deleting and testing |
| `UserGuideForm.cpp / .h` | Modal form that displays the embedded RTF user guide |
| `ExprContext.cpp / .h` | Wrapper around ExprTk that manages variables, arrays, the function library, compilation and evaluation |

## The `ExprContext` class

`ExprContext` has no VCL dependency, so it can be used on its own in other C++ projects. Construct it with the folder that holds the `.expr` files (the folder is created if it does not exist).

```cpp
ExprContext ctx("C:\\WeatherFiles\\WeatherNavigator\\ExpressionScripts");

double waveH = 0.0;
ctx.addVariable("WaveH", waveH);        // creates a variable owned by the context
ctx.addArray("array", 100);

if (!ctx.compileAll())                  // loads and compiles every .expr file
    std::cerr << ctx.lastError();

ctx.setVariable("WaveH", 2.5);

double result;
if (ctx.evaluate("WaveSteepness(WaveH, 8)", result))
    std::cout << result;
```

Note that `addVariable` takes an initial value; the context stores the variable itself, so update it with `setVariable` afterwards.

Main members:

| Area | Methods |
|------|---------|
| Variables and arrays | `addVariable`, `setVariable`, `addArray`, `getArray`, `setArrayValue` |
| Function library | `compileAll`, `listFunctions`, `saveExpression`, `saveFunctionDef`, `deleteExpression` |
| Evaluation | `evaluate` (compiles and caches by expression text), `prepareExpression`, `prepareExpressions`, `evaluatePrepared`, `evaluateAllPrepared` |
| Validation and errors | `checkExpression` (syntax check without storing), `lastError` |

Things to know:

- Register all variables and arrays **before** calling `compileAll()`. Adding one clears the cached expressions.
- `compileAll()` must succeed before expressions can be prepared, evaluated or checked.
- Saving or deleting a function invalidates the compiled library until `compileAll()` is called again.
- Files are saved by writing a temporary file and then replacing the original.
- Most methods return `bool`; on failure, `lastError()` describes the problem.

## Requirements

- Windows
- Embarcadero C++ Builder (VCL; uses `UnicodeString`, `TStringGrid`, `TResourceStream`, etc.)
- A compiler mode supporting **C++17** (`ExprContext` uses `std::filesystem`)
- [ExprTk](https://github.com/ArashPartow/exprtk) header (`exprtk.hpp`)

## Building

1. Clone the repository. **Note:** the project's precompiled header file (PCH file) has not been included due to its size.
2. Make sure `exprtk.hpp` is on the project's include path.
3. Open the project in C++ Builder and enable C++17.
4. Ensure the RTF guide is added to the project resources under the name `FunctionLibraryGuide` (type `RCDATA`), otherwise the User Guide button will fail.
5. Build and run.

## Configuration

The scripts folder is currently hard-coded in two places in `EditForm.cpp`:

```
C:\WeatherFiles\WeatherNavigator\ExpressionScripts
```

`ExprContext` creates the folder on start-up if it is missing, but the path should be changed in both the form's constructor and `ListBox1DblClick`. Moving it into a single constant or a settings file would be a worthwhile improvement.

## Licence

Copyright 2026 Derek Birnie

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this project except in compliance with the License. You may obtain a copy of the License at

<http://www.apache.org/licenses/LICENSE-2.0>

Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License.

This project uses [ExprTk](https://github.com/ArashPartow/exprtk) by Arash Partow, which is distributed under its own licence. See the ExprTk repository for details.
