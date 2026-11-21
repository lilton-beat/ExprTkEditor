//---------------------------------------------------------------------------

#ifndef ExpressionEditorH
#define ExpressionEditorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TEditorForm : public TForm
{
__published:	// IDE-managed Components
	TMainMenu *MainMenu1;
	TMenuItem *File1;
	TMenuItem *File2;
	TMenuItem *Save1;
	TMenuItem *Save2;
private:	// User declarations
public:		// User declarations
	__fastcall TEditorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TEditorForm *EditorForm;
//---------------------------------------------------------------------------
#endif
