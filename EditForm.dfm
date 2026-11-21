object ExpressionEditorForm: TExpressionEditorForm
  Left = 968
  Top = 292
  Margins.Left = 8
  Margins.Top = 8
  Margins.Right = 8
  Margins.Bottom = 8
  Caption = 'Weather Navigator V1.00 Function Library'
  ClientHeight = 1421
  ClientWidth = 1814
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -30
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poDesigned
  StyleName = 'Auric'
  OnCreate = FormCreate
  PixelsPerInch = 240
  TextHeight = 41
  object Panel2: TPanel
    Left = 0
    Top = 1011
    Width = 1814
    Height = 410
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 8
    Margins.Bottom = 8
    Align = alBottom
    TabOrder = 0
    object Label2: TLabel
      Left = 40
      Top = 40
      Width = 259
      Height = 51
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Caption = 'Test Expression:'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
    end
    object Label3: TLabel
      Left = 148
      Top = 118
      Width = 129
      Height = 51
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Caption = 'Output:'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
    end
    object TestExpressionEdit: TEdit
      Left = 300
      Top = 40
      Width = 1525
      Height = 59
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
      TabOrder = 0
      OnKeyDown = TestExpressionEditKeyDown
    end
    object TestButton: TButton
      Left = 1395
      Top = 321
      Width = 190
      Height = 63
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Caption = 'Test'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
      TabOrder = 1
      OnClick = TestButtonClick
    end
    object OutputMemo: TMemo
      Left = 300
      Top = 113
      Width = 1525
      Height = 192
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      Lines.Strings = (
        '')
      ParentFont = False
      ScrollBars = ssVertical
      TabOrder = 2
    end
    object SaveButton: TButton
      Left = 1601
      Top = 321
      Width = 190
      Height = 63
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Caption = 'Save'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
      TabOrder = 3
      OnClick = SaveButtonClick
    end
    object DeleteButton: TButton
      Left = 1191
      Top = 321
      Width = 188
      Height = 63
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Caption = 'Delete'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
      TabOrder = 4
      OnClick = DeleteButtonClick
    end
    object UserGuideButton: TButton
      Left = 40
      Top = 320
      Width = 265
      Height = 63
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Caption = 'User Guide'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ParentFont = False
      TabOrder = 5
      OnClick = UserGuideButtonClick
    end
  end
  object Memo1: TMemo
    Left = 463
    Top = 0
    Width = 1351
    Height = 1011
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 8
    Margins.Bottom = 8
    Align = alClient
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -38
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
  end
  object Panel3: TPanel
    Left = 0
    Top = 0
    Width = 463
    Height = 1011
    Margins.Left = 8
    Margins.Top = 8
    Margins.Right = 8
    Margins.Bottom = 8
    Align = alLeft
    Caption = 'Panel3'
    TabOrder = 2
    object ListBox1: TListBox
      Left = 1
      Top = 81
      Width = 461
      Height = 541
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Align = alClient
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      ItemHeight = 51
      ParentFont = False
      TabOrder = 0
      OnDblClick = ListBox1DblClick
    end
    object Panel4: TPanel
      Left = 1
      Top = 1
      Width = 461
      Height = 80
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Align = alTop
      TabOrder = 1
      object Label5: TLabel
        Left = 145
        Top = 15
        Width = 163
        Height = 51
        Margins.Left = 8
        Margins.Top = 8
        Margins.Right = 8
        Margins.Bottom = 8
        Caption = 'Functions'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -38
        Font.Name = 'Segoe UI'
        Font.Style = []
        ParentFont = False
      end
    end
    object StringGrid1: TStringGrid
      Left = 1
      Top = 622
      Width = 461
      Height = 388
      Margins.Left = 8
      Margins.Top = 8
      Margins.Right = 8
      Margins.Bottom = 8
      Align = alBottom
      ColCount = 2
      DefaultColWidth = 240
      DefaultRowHeight = 60
      RowCount = 6
      FixedRows = 0
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -38
      Font.Name = 'Segoe UI'
      Font.Style = []
      Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing, goFixedRowDefAlign]
      ParentFont = False
      ScrollBars = ssNone
      TabOrder = 2
    end
  end
end
