object CheckNSupPDlg: TCheckNSupPDlg
  Left = 748
  Top = 190
  Caption = 'Check Number of Supporting-Points'
  ClientHeight = 595
  ClientWidth = 598
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object GroupBox1: TGroupBox
    Left = 0
    Top = 0
    Width = 598
    Height = 546
    Align = alClient
    Color = clWhite
    ParentColor = False
    TabOrder = 0
    object CsPChart1: TChart
      Left = 2
      Top = 15
      Width = 594
      Height = 529
      BackWall.Color = clWhite
      Foot.Alignment = taLeftJustify
      Foot.Font.Color = clBlack
      Foot.Font.Height = -13
      Foot.Font.Style = []
      Foot.Text.Strings = (
        'Mittelwert: ;Standarbabw.: ')
      Foot.Visible = False
      LeftWall.Color = 13816530
      Legend.Alignment = laLeft
      Legend.ColorWidth = 15
      Legend.Shadow.HorizSize = 0
      Legend.Shadow.VertSize = 0
      Legend.Symbol.Width = 15
      Legend.Visible = False
      Title.Alignment = taRightJustify
      Title.Font.Color = clBlack
      Title.Font.Height = -13
      Title.Text.Strings = (
        'Mittlere Abweichung')
      Title.Visible = False
      BottomAxis.Automatic = False
      BottomAxis.AutomaticMaximum = False
      BottomAxis.AutomaticMinimum = False
      BottomAxis.Grid.Visible = False
      BottomAxis.LabelsFormat.Font.Height = -19
      BottomAxis.Maximum = 25.000000000000000000
      BottomAxis.MinorTicks.Visible = False
      BottomAxis.Title.Caption = 'X-Axis Parameter'
      BottomAxis.Title.Font.Height = -21
      BottomAxis.TitleSize = 1
      Chart3DPercent = 50
      DepthAxis.Grid.Visible = False
      DepthAxis.Ticks.Visible = False
      LeftAxis.Automatic = False
      LeftAxis.AutomaticMaximum = False
      LeftAxis.AutomaticMinimum = False
      LeftAxis.Grid.Visible = False
      LeftAxis.LabelsFormat.Font.Height = -19
      LeftAxis.Maximum = 128.000000000000000000
      LeftAxis.MinorTicks.Visible = False
      LeftAxis.TicksInner.Visible = False
      LeftAxis.Title.Caption = 'Y-Axis Parameter'
      LeftAxis.Title.Font.Height = -21
      RightAxis.Grid.Visible = False
      RightAxis.MinorTicks.Visible = False
      TopAxis.Grid.Visible = False
      View3D = False
      View3DOptions.Elevation = 324
      View3DOptions.HorizOffset = 9
      View3DOptions.VertOffset = 5
      View3DOptions.Zoom = 93
      Align = alClient
      BevelInner = bvSpace
      BevelOuter = bvNone
      BorderWidth = 15
      Color = clWhite
      TabOrder = 0
      DefaultCanvas = 'TGDIPlusCanvas'
      ColorPaletteIndex = 13
      object CsPSeries1: TBarSeries
        Marks.Visible = False
        Marks.Callout.Length = 0
        PercentFormat = '##0.##,%'
        SeriesColor = clRed
        Title = 'SeriesRot'
        BarWidthPercent = 25
        XValues.Name = 'X'
        XValues.Order = loAscending
        YValues.Name = 'Balken'
        YValues.Order = loNone
      end
    end
  end
  object GroupBox2: TGroupBox
    Left = 0
    Top = 546
    Width = 598
    Height = 49
    Align = alBottom
    Anchors = [akLeft, akBottom]
    TabOrder = 1
    object OKBtn: TButton
      Left = 31
      Top = 16
      Width = 75
      Height = 25
      Caption = 'OK'
      Default = True
      ModalResult = 1
      TabOrder = 0
    end
    object CancelBtn: TButton
      Left = 111
      Top = 16
      Width = 75
      Height = 25
      Cancel = True
      Caption = 'Abbrechen'
      ModalResult = 2
      TabOrder = 1
    end
    object ButtonCopy: TButton
      Left = 224
      Top = 16
      Width = 73
      Height = 25
      Caption = 'Copy'
      TabOrder = 2
      OnClick = ButtonCopyClick
    end
  end
end
