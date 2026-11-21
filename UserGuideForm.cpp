// UserGuideForm.cpp
// Window for user guide for the expression editor
// Copyright 2026 Derek Birnie

//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "UserGuideForm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TUGForm *UGForm;
//---------------------------------------------------------------------------
__fastcall TUGForm::TUGForm(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TUGForm::PrintButtonClick(TObject *Sender)
{
    if (PrintDialog1->Execute())
	{
			RichEdit1->Print("Function Library User Guide");
    }
}

//---------------------------------------------------------------------------

void __fastcall TUGForm::CloseButtonClick(TObject *Sender)
{
       Close();
}
//---------------------------------------------------------------------------

