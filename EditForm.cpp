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
__fastcall TExpressionEditorForm::TExpressionEditorForm(TComponent* Owner) :
    TForm(Owner), ctx("C:\\WeatherFiles\\WeatherNavigator\\ExpressionScripts"), UGForm(nullptr)
{
}

__fastcall TExpressionEditorForm::~TExpressionEditorForm()
{
    if (UGForm)
    {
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

    ctx.addVariable("WaveH", WaveH);
    ctx.addVariable("WaveD", WaveD);
    ctx.addVariable("WaveP", WaveP);
    ctx.addVariable("WindS", WindS);
    ctx.addVariable("WindD", WindD);
    ctx.addVariable("WindG", WindG);
    ctx.addArray("array", 100); // Maximum 100 parameters

    if (!ctx.compileAll()) {
        OutputMemo->Lines->Clear();
        OutputMemo->Lines->Add("ERROR: Failed to compile all expressions:");
        OutputMemo->Lines->Add(ctx.lastError().c_str());
        return; // Stop if compilation fails
    }

    OutputMemo->Lines->Clear();
    OutputMemo->Lines->Add("All expressions compiled and prepared");
}
//---------------------------------------------------------------------------
void __fastcall TExpressionEditorForm::UpdateListBox()
{
    std::vector<std::string> tempS = ctx.listFunctions();
    ListBox1->Items->Clear();
    for (int z = 0; z < tempS.size(); z++) {
        ListBox1->Items->Add(UnicodeString(tempS[z].c_str()));
    }
}
//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::ListBox1DblClick(TObject* Sender)
{
    if (ListBox1->ItemIndex != -1) {
        String fileName = ListBox1->Items->Strings[ListBox1->ItemIndex];

        String basePath =
            L"C:\\WeatherFiles\\WeatherNavigator\\ExpressionScripts\\";

        String fullPath = basePath + fileName + L".expr";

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

    std::regex pattern("^Function\\s+([A-Za-z_][A-Za-z0-9_]*)\\s*"
                       "\\(([^)]*)\\)");

    std::smatch match;

    if (!std::regex_search(text, match, pattern)) {
        ShowMessage("Could not find a valid function name.");
        return;
    }

    const std::string functionName = match[1].str();

    if (!ctx.saveExpression(functionName, text)) {
        ShowMessage("Failed to save " + String(functionName.c_str()) + ".expr");
        return;
    }

    // Rebuild the in-memory function library immediately.
    if (!ctx.compileAll()) {
        OutputMemo->Lines->Add("Function library failed to compile:");
        OutputMemo->Lines->Add(ctx.lastError().c_str());

        return;
    }

    // Refresh the function list.
    ListBox1->Items->Clear();

    const std::vector<std::string> functions = ctx.listFunctions();

    for (const std::string &name : functions)
        ListBox1->Items->Add(name.c_str());

    OutputMemo->Lines->Clear();
    OutputMemo->Lines->Add(
        "Saved and compiled: " + String(functionName.c_str()));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------


std::string TExpressionEditorForm::UniToStd(
    const System::UnicodeString &ustr)
{
    const System::UTF8String utf8 = ustr;
    return std::string(
        utf8.c_str(),
        utf8.c_str() + utf8.Length());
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

        OutputMemo->Lines->Clear();
        OutputMemo->Lines->Add("Deleted " + StdToUni(functionName));
        Memo1->Lines->Clear();

    } else {
        ShowMessage("Deletion canceled.");
    }

    //-----------------------------------------------------------------------

    //-----------------------------------------------------------------------

    // Refresh the function list.
    ListBox1->Items->Clear();

    const std::vector<std::string> functions = ctx.listFunctions();

    for (const std::string &name : functions)
        ListBox1->Items->Add(name.c_str());

    OutputMemo->Lines->Clear();
    OutputMemo->Lines->Add("Deleted: " + String(functionName.c_str()));
}
//---------------------------------------------------------------------------

void __fastcall TExpressionEditorForm::UserGuideButtonClick(TObject* Sender)
{
    if (!UGForm)
    {
        UGForm = new TUGForm(nullptr);
    }

    TResourceStream* RtfStream = new TResourceStream((NativeUInt)HInstance,
        L"FunctionLibraryGuide", RT_RCDATA);

    try {
        UGForm->RichEdit1->Lines->LoadFromStream(RtfStream);
    }
    __finally {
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

