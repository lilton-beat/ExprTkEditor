// ExpressionEditor.cpp
// Main function for the expression editor
// Copyright 2026 Derek Birnie

#include <vcl.h>
#pragma hdrstop

#include <tchar.h>
#include <Vcl.Styles.hpp>
#include <Vcl.Themes.hpp>

#include "EditForm.h"
#include "UserGuideForm.h"

//USEFORM("UserGuideForm.cpp", UGForm);
//USEFORM("EditForm.cpp", ExpressionEditorForm);

//---------------------------------------------------------------------------
USEFORM("UserGuideForm.cpp", UGForm);
USEFORM("EditForm.cpp", ExpressionEditorForm);
//---------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
    try
    {
        // Set DPI awareness
        SetProcessDpiAwarenessContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

        // Initialize the VCL application
        Application->Initialize();
        Application->MainFormOnTaskBar = true;

		// Set the VCL style
		TStyleManager::TrySetStyle("Aqua Graphite");
		// Create the main form
		Application->CreateForm(__classid(TExpressionEditorForm), &ExpressionEditorForm);
		Application->Run();

        return 0;
    }
    catch (Exception &exception)
    {
        Application->ShowException(&exception);
    }
    catch (...)
    {
        Application->ShowException(
            new Exception("An unknown error occurred."));
    }

    return 1;
}












