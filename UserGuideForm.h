//---------------------------------------------------------------------------

#ifndef UserGuideFormH
#define UserGuideFormH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TUGForm : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
	TButton *PrintButton;
	TButton *CloseButton;
	TRichEdit *RichEdit1;
	TPrintDialog *PrintDialog1;
	void __fastcall PrintButtonClick(TObject *Sender);
	void __fastcall CloseButtonClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TUGForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TUGForm *UGForm;
//---------------------------------------------------------------------------
#endif
