//---------------------------------------------------------------------------
// EditForm.cpp
// Main interface for the expression editor
// Copyright 2026 Derek Birnie

#include <vcl.h>
#pragma hdrstop
#include <vector>
#include <sstream>
#include <regex>
#include <string>
#include <locale>
#include <codecvt>

#include "EditForm.h"
#include "UserGuideForm.h"
#include "ExprContext.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TExpressionEditorForm* ExpressionEditorForm;
//---------------------------------------------------------------------------
const String TExpressionEditorForm::ScriptDir =
	L"C:\\WeatherFiles\\WeatherNavigator\\ExpressionScripts";

__fastcall TExpressionEditorForm::TExpressionEditorForm(TComponent* Owner) :
	TForm(Owner), ctx(UniToStd(ScriptDir)),
	UGForm(nullptr)
{
}

__fastcall TExpressionEditorForm::~TExpressionEditorForm()
{
    if (UGForm) {
        delete UGForm;
        UGForm = nullptr;
    }
}

//---------------------------------------------------------------------------
void __fastcall TExpressionEditorForm::FormCreate(TObject* Sender)
{
    WaveH = 0.0;
    WaveD = 0.0;
    WaveP = 0.0;
    WindS = 0.0;
    WindD = 0.0;
    WindG = 0.0;

    StringGrid1->Cells[0][0] = "WaveH";
    StringGrid1->Cells[0][1] = "WaveD";
    StringGrid1->Cells[0][2] = "WaveP";
    StringGrid1->Cells[1][0] = WaveH;
    StringGrid1->Cells[1][1] = WaveD;
    StringGrid1->Cells[1][2] = WaveP;

    StringGrid1->Cells[0][3] = "WindS";
    StringGrid1->Cells[0][4] = "WindD";
    StringGrid1->Cells[0][5] = "WindG";
    StringGrid1->Cells[1][3] = WindS;
    StringGrid1->Cells[1][4] = WindD;
    StringGrid1->Cells[1][5] = WindG;

    UpdateListBox();

    struct VarInit { const char* name; double value; };

    const VarInit variables[] = {
        { "WaveH", WaveH }, { "WaveD", WaveD }, { "WaveP", WaveP },
        { "WindS", WindS }, { "WindD", WindD }, { "WindG", WindG }
    };

    for (const VarInit &v : variables) {
        if (!ctx.addVariable(v.name, v.value)) {
            ReportInitError("variable", v.name);
            return;
        }
    }

    if (!ctx.addArray("array", 100)) {   // Maximum 100 parameters
        ReportInitError("array", "array");
        return;
    }

    if (!ctx.compileAll()) {
        OutputMemo->Lines->Clear();
        OutputMemo->Lines->Add("ERROR: Failed to compile all expressions:");
        OutputMemo->Lines->Add(ctx.lastError().c_str());
        return;
    }

    OutputMemo->Lines->Clear();
    OutputMemo->Lines->Add("All expressions compiled and prepared");
}
//---------------------------------------------------------------------------
void __fastcall TExpressionEditorForm::UpdateListBox()
{
    std::vector<std::string> tempS = ctx.listFunctions();
    ListBox1->Items->Clear();
	for (std::size_t z = 0; z < tempS.size(); z++) {
        ListBox1->Items->Add(UnicodeString(tempS[z].c_str()));
    }
}
//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::ListBox1DblClick(TObject* Sender)
{
    if (ListBox1->ItemIndex != -1) {
        String fileName = ListBox1->Items->Strings[ListBox1->ItemIndex];

		String fullPath = ScriptDir + L"\\" + fileName + L".expr";

        if (FileExists(fullPath)) {
            Memo1->Lines->LoadFromFile(fullPath, TEncoding::UTF8);
        } else {
            ShowMessage("File not found: " + fullPath);
        }
    }
}

//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::TestButtonClick(TObject* Sender)
{
	TestExpression();
}
//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::SaveButtonClick(TObject* Sender)
{
    const String definition = Memo1->Text.Trim();

    if (definition.IsEmpty()) {
        ShowMessage("There is no function definition to save.");
        return;
    }

	std::string text = UniToStd(definition);

    // Capture name, parameter list, and body (including braces).
    std::regex pattern(
        "^Function\\s+([A-Za-z_][A-Za-z0-9_]*)\\s*"
        "\\(([^)]*)\\)\\s*"
        "\\{([\\s\\S]*)\\}\\s*$");

    std::smatch match;

    if (!std::regex_match(text, match, pattern)) {
        ShowMessage("Invalid function definition. Expected:\n\n"
                    "Function Name(param1, param2)\n{\n    body\n}");
        return;
    }

    const std::string functionName = match[1].str();
    const std::string params       = TrimCopy(match[2].str());
	const std::string body         = TrimCopy(match[3].str());

    // saveFunctionDef() re-parses the reconstructed definition and
    // rejects malformed ones before touching the file system.
    if (!ctx.saveFunctionDef(functionName, params, body)) {
        ShowMessage("Invalid function definition:\n" +
                    String(ctx.lastError().c_str()));
        return;
    }

    // Rebuild the in-memory function library immediately.
    if (!ctx.compileAll()) {
        OutputMemo->Lines->Add("Function library failed to compile:");
        OutputMemo->Lines->Add(ctx.lastError().c_str());
        return;
    }

    UpdateListBox();

    OutputMemo->Lines->Clear();
    OutputMemo->Lines->Add(
        "Saved and compiled: " + String(functionName.c_str()));
}
//---------------------------------------------------------------------------

std::string TExpressionEditorForm::UniToStd(const System::UnicodeString &ustr)
{
    const System::UTF8String utf8 = ustr;
    return std::string(utf8.c_str(), utf8.c_str() + utf8.Length());
}

System::UnicodeString TExpressionEditorForm::StdToUni(const std::string &str)
{
    const System::UTF8String utf8(str.c_str());
    return System::UTF8ToUnicodeString(utf8);
}

void __fastcall TExpressionEditorForm::DeleteButtonClick(TObject* Sender)
{
    const String definition = Memo1->Text.Trim();

    if (definition.IsEmpty()) {
        ShowMessage("Load a function into the editor to delete it.");
        return;
    }

    std::string text = UniToStd(definition);

    std::regex pattern("^Function\\s+([A-Za-z_][A-Za-z0-9_]*)\\s*"
                       "\\(([^)]*)\\)");

    std::smatch match;

    if (!std::regex_search(text, match, pattern)) {
        ShowMessage("Could not find a valid function name.");
        return;
    }

    const std::string functionName = match[1].str();

    if (MessageDlg(
            "Are you sure you want to delete " + StdToUni(functionName) + "?",
            mtConfirmation, TMsgDlgButtons() << mbOK << mbCancel, 0) == mrOk)
    {
        if (!ctx.deleteExpression(functionName)) {
            ShowMessage("Failed to delete " + StdToUni(functionName) + ".expr");
            return;
        }

        // Rebuild the in-memory function library immediately.
        if (!ctx.compileAll()) {
            OutputMemo->Lines->Add("Function library failed to compile:");
            OutputMemo->Lines->Add(ctx.lastError().c_str());
            return;
        }

		Memo1->Lines->Clear();

		} else {
			ShowMessage("Deletion canceled.");
			return;
		}

    // Refresh the function list.
	UpdateListBox();

    OutputMemo->Lines->Clear();
	OutputMemo->Lines->Add("Deleted: " + StdToUni(functionName));
}
//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::UserGuideButtonClick(TObject* Sender)
{
    if (!UGForm) {
        UGForm = new TUGForm(nullptr);
	}

    TResourceStream* RtfStream =
        new TResourceStream((NativeUInt)HInstance, L"MYUSERGUIDE", RT_RCDATA);

    try {
        UGForm->RichEdit1->Lines->LoadFromStream(RtfStream);
    } __finally
    {
        delete RtfStream;
    }

    int leftMargin = 40;
    int rightMargin = 40;
    UGForm->RichEdit1->Perform(EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
        MAKELPARAM(leftMargin, rightMargin));

    UGForm->ShowModal();
}

//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::TestExpression()
{
    OutputMemo->Lines->Clear();

    // ------------------------------------------------------------
    // Read the six test values from the grid.
    // ------------------------------------------------------------
    try {
        WaveH = StrToFloat(StringGrid1->Cells[1][0]);
        WaveD = StrToFloat(StringGrid1->Cells[1][1]);
        WaveP = StrToFloat(StringGrid1->Cells[1][2]);
        WindS = StrToFloat(StringGrid1->Cells[1][3]);
        WindD = StrToFloat(StringGrid1->Cells[1][4]);
        WindG = StrToFloat(StringGrid1->Cells[1][5]);
    } catch (...) {
        OutputMemo->Lines->Add(
            "One or more test values are not valid numbers.");
        return;
    }

    // ------------------------------------------------------------
    // Update the ExprContext variables.
    // These values are used by the already-compiled expression.
    // ------------------------------------------------------------
    if (!ctx.setVariable("WaveH", WaveH) || !ctx.setVariable("WaveD", WaveD) ||
        !ctx.setVariable("WaveP", WaveP) || !ctx.setVariable("WindS", WindS) ||
        !ctx.setVariable("WindD", WindD) || !ctx.setVariable("WindG", WindG))
    {
        OutputMemo->Lines->Add(
            "Failed to update one or more expression variables.");
        OutputMemo->Lines->Add(ctx.lastError().c_str());
        return;
    }

    const std::string testExpression =
        UniToStd(TestExpressionEdit->Text.Trim());

    if (testExpression.empty()) {
        OutputMemo->Lines->Add("Enter a test expression.");
        return;
    }

    // ------------------------------------------------------------
    // Compile/cache the test expression if necessary, then evaluate.
    // ------------------------------------------------------------
    double result = 0.0;

    if (!ctx.evaluate(testExpression, result)) {
        OutputMemo->Lines->Add("Test expression failed:");
        OutputMemo->Lines->Add(ctx.lastError().c_str());
        return;
    }

    // ------------------------------------------------------------
    // Display the result.
    // ------------------------------------------------------------
    OutputMemo->Lines->Add("Expression: " + TestExpressionEdit->Text);

    OutputMemo->Lines->Add("Result: " + FloatToStr(result));
}

void __fastcall TExpressionEditorForm::TestExpressionEditKeyDown(
	TObject* Sender, WORD &Key, TShiftState Shift)
{
    if (Key == VK_RETURN) {
        Key = 0; // Prevent default behavior
        TestExpression();
    }
}
//---------------------------------------------------------------------------

std::string TExpressionEditorForm::TrimCopy(const std::string &s)
{
    const std::size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return "";
    const std::size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::ReportInitError(
	const char* kind, const std::string& name)
{
    OutputMemo->Lines->Clear();
    OutputMemo->Lines->Add(
        (String("ERROR: Failed to register ") + kind + " '" +
         name.c_str() + "':").c_str());
    OutputMemo->Lines->Add(ctx.lastError().c_str());
    OutputMemo->Lines->Add(
        "Check for a .expr file in the function directory that "
        "uses this name, then restart.");
}





