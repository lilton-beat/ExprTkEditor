//---------------------------------------------------------------------------

#ifndef EditFormH
#define EditFormH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.Dialogs.hpp>
#include "exprtk.hpp"
#include <Vcl.Grids.hpp>
#include "ExprContext.h"
#include "UserGuideForm.h"
//---------------------------------------------------------------------------
class TExpressionEditorForm : public TForm
{
  __published: // IDE-managed Components
    TPanel* Panel2;
    TMemo* Memo1;
    TLabel* Label2;
    TLabel* Label3;
	TEdit *TestExpressionEdit;
    TButton* TestButton;
    TPanel* Panel3;
    TListBox* ListBox1;
	TPanel* Panel4;
    TLabel* Label5;
    TStringGrid* StringGrid1;
	TMemo *OutputMemo;
	TButton *SaveButton;
	TButton *DeleteButton;
	TButton *UserGuideButton;
    void __fastcall FormCreate(TObject* Sender);
	void __fastcall ListBox1DblClick(TObject *Sender);
	void __fastcall TestButtonClick(TObject *Sender);
	void __fastcall SaveButtonClick(TObject *Sender);
	void __fastcall DeleteButtonClick(TObject *Sender);
	void __fastcall UserGuideButtonClick(TObject *Sender);
	void __fastcall TestExpressionEditKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);

  private: // User declarations
	ExprContext ctx;
	std::string mockName;
	std::string mockExpression;
	void __fastcall UpdateListBox();
	std::string UniToStd(const UnicodeString& ustr);
	System::UnicodeString StdToUni(const std::string& str);
	double WaveH, WaveP, WaveD, WindS, WindD, WindG;
    void __fastcall TestExpression();
    TUGForm* UGForm;
  public: // User declarations
	__fastcall TExpressionEditorForm(TComponent* Owner);
    __fastcall ~TExpressionEditorForm();
};
//---------------------------------------------------------------------------
extern PACKAGE TExpressionEditorForm* ExpressionEditorForm;
//---------------------------------------------------------------------------
#endif

/*
Test on these:
Before relying on it for long time-series runs, I recommend testing these cases:

A function with 0 parameters.

A function with 2 parameters.

A function with 12 parameters.

A function calling another function defined in a different .expr file.

A missing function file or malformed definition.

Duplicate function names.

Duplicate parameter names.

An incorrect number of function arguments.

A function parameter having the same name as a global variable.

Saving or deleting a function followed by compileAll().

Repeated evaluation after changing scalar variables and array elements.

An expression returning NaN or infinity.
*/

