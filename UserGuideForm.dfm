object UGForm: TUGForm
  Left = 0
  Top = 0
  Margins.Left = 8
  Margins.Top = 8
  Margins.Right = 8
  Margins.Bottom = 8
  Caption = 'User Guide'
  ClientHeight = 1112
  ClientWidth = 1568
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -30
  Font.Name = 'Segoe UI'
  Font.Style = []
  StyleName = 'Amethyst Kamri'
  PixelsPerInch = 240
  TextHeight = 41
  object Panel1: TPanel
    Left = 0
    Top = 1009
    Width = 1568
    Height = 103
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 8
    Margins.Bottom = 8
    Align = alBottom
    TabOrder = 0
    DesignSize = (
      1568
      103)
    object PrintButton: TButton
      Left = 1040
      Top = 20
      Width = 188
      Height = 63
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Anchors = [akRight, akBottom]
      Caption = 'Print'
      TabOrder = 0
      OnClick = PrintButtonClick
    end
    object CloseButton: TButton
      Left = 1300
      Top = 20
      Width = 188
      Height = 63
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Anchors = [akRight, akBottom]
      Caption = 'Close'
      TabOrder = 1
      OnClick = CloseButtonClick
    end
  end
  object RichEdit1: TRichEdit
    AlignWithMargins = True
    Left = 16
    Top = 16
    Width = 1536
    Height = 977
    Margins.Left = 16
    Margins.Top = 16
    Margins.Right = 16
    Margins.Bottom = 16
    Align = alClient
    Color = clWhite
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -37
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 1
  end
  object PrintDialog1: TPrintDialog
    Options = [poPageNums]
    Left = 80
    Top = 1029
  end
end
