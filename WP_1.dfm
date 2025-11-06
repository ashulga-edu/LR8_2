object FrmExchange: TFrmExchange
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsDialog
  Caption = #1054#1073#1084#1110#1085' '#1074#1072#1083#1102#1090#1080
  ClientHeight = 307
  ClientWidth = 598
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  KeyPreview = True
  Position = poScreenCenter
  OnClick = FormCreate
  OnCreate = FormCreate
  TextHeight = 15
  object LbCurrency: TLabel
    Left = 315
    Top = 8
    Width = 56
    Height = 21
    Caption = #1042#1072#1083#1102#1090#1072':'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object LbBuyRate: TLabel
    Left = 8
    Top = 119
    Width = 89
    Height = 21
    Caption = #1050#1091#1088#1089' '#1082#1091#1087#1110#1074#1083#1110':'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object LbSellRate: TLabel
    Left = 8
    Top = 148
    Width = 104
    Height = 21
    Caption = #1050#1091#1088#1089' '#1087#1088#1086#1076#1072#1078#1091':'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object LbAmount: TLabel
    Left = 8
    Top = 175
    Width = 40
    Height = 21
    Caption = #1057#1091#1084#1072':'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object LblResult: TLabel
    Left = 8
    Top = 209
    Width = 93
    Height = 21
    Caption = #1056#1077#1079#1091#1083#1100#1090#1072#1090': '#8212
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object RgDirection: TRadioGroup
    Left = 8
    Top = 8
    Width = 289
    Height = 105
    Caption = #1054#1087#1077#1088#1072#1094#1110#1103
    Columns = 2
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ItemIndex = 0
    Items.Strings = (
      #1050#1091#1087#1080#1090#1080' '#1074#1072#1083#1102#1090#1091
      #1055#1088#1086#1076#1072#1090#1080' '#1074#1072#1083#1102#1090#1091)
    ParentFont = False
    TabOrder = 0
    OnClick = RgDirectionClick
  end
  object CbCurrency: TComboBox
    Left = 394
    Top = 8
    Width = 145
    Height = 23
    Style = csDropDownList
    ItemIndex = 0
    TabOrder = 1
    Text = 'USD'
    OnClick = CbCurrencyChange
    Items.Strings = (
      'USD'
      'EUR'
      'PLN')
  end
  object EdBuyRate: TEdit
    Left = 119
    Top = 119
    Width = 121
    Height = 23
    TabOrder = 2
    TextHint = '39.50'
    OnKeyPress = EdNumericKeyPress
  end
  object EdSellRate: TEdit
    Left = 118
    Top = 148
    Width = 121
    Height = 23
    TabOrder = 3
    TextHint = '40.20'
    OnKeyPress = EdNumericKeyPress
  end
  object EdAmount: TEdit
    Left = 118
    Top = 177
    Width = 121
    Height = 23
    TabOrder = 4
    TextHint = #1057#1091#1084#1072' '#1091' '#1075#1088#1085'/'#1074#1072#1083#1102#1090#1110
    OnKeyPress = EdNumericKeyPress
  end
  object BtnCalc: TButton
    Left = 8
    Top = 256
    Width = 104
    Height = 41
    Caption = #1056#1086#1079#1088#1072#1093#1091#1074#1072#1090#1080
    TabOrder = 5
    OnClick = BtnCalcClick
  end
  object BtnClose: TButton
    Left = 128
    Top = 256
    Width = 111
    Height = 41
    Caption = #1042#1080#1093#1110#1076
    TabOrder = 6
    OnClick = BtnCloseClick
  end
end
