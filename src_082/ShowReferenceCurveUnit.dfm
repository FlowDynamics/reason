object ShowReferenceCurveDlg: TShowReferenceCurveDlg
  Left = 844
  Top = 166
  Width = 266
  Height = 226
  Caption = 'Show Measurement Curve'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Bevel1: TBevel
    Left = 8
    Top = 8
    Width = 241
    Height = 137
    Shape = bsFrame
  end
  object ShowReferenceCurveCheckBox1: TCheckBox
    Left = 32
    Top = 18
    Width = 161
    Height = 33
    Caption = 'show measurement curve'
    TabOrder = 0
  end
  object LoOGroupBox1: TGroupBox
    Left = 16
    Top = 56
    Width = 225
    Height = 73
    Caption = 'index of data-points to use as measurement'
    TabOrder = 1
    object FromLabel: TLabel
      Left = 24
      Top = 24
      Width = 23
      Height = 13
      Caption = 'from:'
    end
    object ToLabel: TLabel
      Left = 120
      Top = 24
      Width = 12
      Height = 13
      Caption = 'to:'
    end
    object ShowCurveFromEdit: TEdit
      Left = 24
      Top = 40
      Width = 65
      Height = 21
      TabOrder = 0
      Text = 'ShowCurveFromEdit'
    end
    object ShowCurveToEdit: TEdit
      Left = 120
      Top = 40
      Width = 65
      Height = 21
      TabOrder = 1
      Text = 'ShowCurveToEdit'
    end
  end
  object OKBtn: TButton
    Left = 55
    Top = 156
    Width = 75
    Height = 25
    Caption = 'OK'
    Default = True
    ModalResult = 1
    TabOrder = 2
    OnClick = OKBtnClick
  end
  object CancelBtn: TButton
    Left = 135
    Top = 156
    Width = 75
    Height = 25
    Cancel = True
    Caption = 'Abbrechen'
    ModalResult = 2
    TabOrder = 3
    OnClick = CancelBtnClick
  end
end
