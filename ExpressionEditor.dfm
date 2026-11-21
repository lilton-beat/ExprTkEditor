object EditorForm: TEditorForm
  Left = 0
  Top = 0
  Margins.Left = 8
  Margins.Top = 8
  Margins.Right = 8
  Margins.Bottom = 8
  Caption = 'Expression Editor'
  ClientHeight = 1112
  ClientWidth = 1568
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -30
  Font.Name = 'Segoe UI'
  Font.Style = []
  Menu = MainMenu1
  PixelsPerInch = 240
  TextHeight = 41
  object MainMenu1: TMainMenu
    Left = 120
    Top = 20
    object File1: TMenuItem
      Caption = 'File'
      object File2: TMenuItem
        Caption = 'Open'
      end
      object Save1: TMenuItem
        Caption = 'Save'
      end
      object Save2: TMenuItem
        Caption = 'Exit'
      end
    end
  end
end
