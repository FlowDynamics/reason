object ReasonsForm: TReasonsForm
  Left = 196
  Top = 142
  Caption = ' :: Reason ::'
  ClientHeight = 797
  ClientWidth = 984
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  KeyPreview = True
  Menu = MainMenu1
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Memo1: TMemo
    Left = 0
    Top = 737
    Width = 984
    Height = 60
    Align = alBottom
    Color = clBlack
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clLime
    Font.Height = -12
    Font.Name = 'Courier'
    Font.Style = []
    ParentFont = False
    ScrollBars = ssVertical
    TabOrder = 0
  end
  object PageControl1: TPageControl
    Left = 0
    Top = 0
    Width = 984
    Height = 737
    ActivePage = AnthillPlot
    Align = alClient
    Anchors = [akTop, akRight]
    MultiLine = True
    ScrollOpposite = True
    TabOrder = 1
    object AnthillPlot: TTabSheet
      Caption = 'Anthill Plot'
      ImageIndex = 2
      object RadioGroup5: TRadioGroup
        Left = 0
        Top = 65
        Width = 130
        Height = 534
        Align = alLeft
        Caption = 'X-Axis Parameters ...'
        TabOrder = 0
        OnClick = ReplotAnthillClick
        OnEnter = ReplotAnthillClick
      end
      object AnthillChart1: TChart
        Left = 130
        Top = 65
        Width = 716
        Height = 534
        Cursor = crCross
        BackWall.Color = clWhite
        Foot.Alignment = taLeftJustify
        Foot.Font.Color = clBlack
        Foot.Font.Height = -13
        Foot.Font.Style = []
        Foot.Text.Strings = (
          'Mittelwert: ;Standarbabw.: ')
        Foot.Visible = False
        LeftWall.Color = 13816530
        Legend.Shadow.HorizSize = 0
        Legend.Shadow.VertSize = 0
        Legend.Visible = False
        Title.Alignment = taRightJustify
        Title.Font.Color = clBlack
        Title.Font.Height = -13
        Title.Text.Strings = (
          'Mittelwert: ;Standarbabweichung: ')
        Title.Visible = False
        BottomAxis.AxisValuesFormat = '#,##0.######'
        BottomAxis.ExactDateTime = False
        BottomAxis.Grid.Visible = False
        BottomAxis.LabelsFormat.Font.Height = -19
        BottomAxis.LabelStyle = talValue
        BottomAxis.MinorTicks.Visible = False
        BottomAxis.Title.Caption = 'Y-Axis Parameter'
        BottomAxis.Title.Font.Height = -21
        BottomAxis.TitleSize = 1
        Chart3DPercent = 50
        DepthAxis.Grid.Visible = False
        DepthAxis.Ticks.Visible = False
        LeftAxis.AxisValuesFormat = '#,##0.######'
        LeftAxis.Grid.Visible = False
        LeftAxis.LabelsFormat.Font.Height = -19
        LeftAxis.MinorTicks.Visible = False
        LeftAxis.TicksInner.Visible = False
        LeftAxis.Title.Caption = 'X-Axis Parameter'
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
        BevelOuter = bvNone
        BorderWidth = 15
        Color = clWhite
        TabOrder = 1
        DefaultCanvas = 'TGDIPlusCanvas'
        ColorPaletteIndex = 13
        object AnthillSeries2: TLineSeries
          SeriesColor = clBlack
          Title = 'AnthillSeries2'
          Brush.BackColor = clDefault
          LinePen.Style = psDash
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object AnthillSeries1: TPointSeries
          Legend.Visible = False
          Marks.BackColor = 4227072
          Marks.Callout.Length = 8
          Marks.Color = 4227072
          PercentFormat = '##0.##,%'
          SeriesColor = clBlue
          ShowInLegend = False
          Title = 'AnthillSeries1'
          OnClick = AnthillSeries1Click
          ClickableLine = False
          Pointer.Brush.Color = clRed
          Pointer.HorizSize = 3
          Pointer.InflateMargins = True
          Pointer.Pen.Visible = False
          Pointer.Style = psRectangle
          Pointer.VertSize = 3
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
      end
      object RadioGroup6: TRadioGroup
        Left = 846
        Top = 65
        Width = 130
        Height = 534
        Align = alRight
        Caption = 'Y-Axis Parameters ...'
        TabOrder = 2
        OnClick = ReplotAnthillClick
        OnEnter = ReplotAnthillClick
      end
      object GroupBox10: TGroupBox
        Left = 0
        Top = 599
        Width = 976
        Height = 110
        Align = alBottom
        TabOrder = 3
        object GroupBox13: TGroupBox
          Left = 144
          Top = 24
          Width = 257
          Height = 65
          Caption = 'X-Axis Min/Max-Values'
          TabOrder = 0
          object Min_Wert_XAxis: TEdit
            Left = 16
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'Min_Wert_XAxis'
          end
          object Max_Wert_XAxis: TEdit
            Left = 104
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 1
            Text = 'Max_Wert_XAxis'
          end
          object UseMinMaxXAxis: TButton
            Left = 200
            Top = 24
            Width = 41
            Height = 21
            Caption = 'Use'
            TabOrder = 2
            OnClick = UseMinMaxXAxisClick
          end
        end
        object GroupBox11: TGroupBox
          Left = 408
          Top = 24
          Width = 257
          Height = 65
          Caption = 'Y-Axis Min/Max-Values'
          TabOrder = 1
          object Min_Wert_YAxis: TEdit
            Left = 16
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'Min_Wert_YAxis'
          end
          object Max_Wert_YAxis: TEdit
            Left = 104
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 1
            Text = 'Max_Wert_YAxis'
          end
          object UseMinMaxYAxis: TButton
            Left = 200
            Top = 24
            Width = 41
            Height = 21
            Caption = 'Use'
            TabOrder = 2
            OnClick = UseMinMaxYAxisClick
          end
        end
        object GroupBox15: TGroupBox
          Left = 8
          Top = 24
          Width = 129
          Height = 65
          Caption = 'Number of Raster'
          TabOrder = 2
          object NumberofRaster: TEdit
            Left = 24
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'NumberofRaster'
          end
        end
      end
      object GroupBox14: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 4
        DesignSize = (
          976
          65)
        object Panel5: TPanel
          Left = 520
          Top = 20
          Width = 150
          Height = 28
          BevelInner = bvLowered
          BevelOuter = bvLowered
          Color = clWhite
          TabOrder = 0
          Visible = False
          object Label15: TLabel
            Left = 8
            Top = 6
            Width = 56
            Height = 16
            Caption = 'Label15'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlue
            Font.Height = -15
            Font.Name = 'MS Sans Serif'
            Font.Style = [fsBold]
            ParentFont = False
          end
        end
        object Panel6: TPanel
          Left = 300
          Top = 20
          Width = 150
          Height = 28
          BevelInner = bvLowered
          BevelOuter = bvLowered
          Color = clWhite
          TabOrder = 1
          Visible = False
          object Label16: TLabel
            Left = 8
            Top = 6
            Width = 56
            Height = 16
            Caption = 'Label16'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlue
            Font.Height = -15
            Font.Name = 'MS Sans Serif'
            Font.Style = [fsBold]
            ParentFont = False
            Visible = False
          end
        end
        object Copy3: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          TabOrder = 2
          OnClick = Copy3Click
        end
        object ReplotAnthill: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          TabOrder = 3
          OnClick = ReplotAnthillClick
        end
        object Correlation: TButton
          Left = 160
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Correlate'
          TabOrder = 4
          OnClick = CorrelationClick
        end
        object LoadingDataGroupBox: TGroupBox
          Left = 792
          Top = 8
          Width = 145
          Height = 49
          Anchors = [akTop, akRight]
          Caption = 'Loading Data ...'
          TabOrder = 5
          object LoadingDataProgressBar: TProgressBar
            Left = 24
            Top = 21
            Width = 97
            Height = 16
            TabOrder = 0
          end
        end
      end
    end
    object Distribution: TTabSheet
      Caption = 'Distribution'
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object GroupBox4: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 0
        object Label3: TLabel
          Left = 800
          Top = 20
          Width = 48
          Height = 13
          Caption = 'Mittelwert:'
        end
        object Label4: TLabel
          Left = 784
          Top = 36
          Width = 69
          Height = 13
          Caption = 'Standardabw.:'
        end
        object MittelwertLabel1: TLabel
          Left = 848
          Top = 20
          Width = 77
          Height = 13
          Caption = 'MittelwertLabel1'
        end
        object StandardabwLabel1: TLabel
          Left = 856
          Top = 36
          Width = 95
          Height = 13
          Caption = 'StandardabwLabel1'
        end
        object Panel2: TPanel
          Left = 520
          Top = 20
          Width = 150
          Height = 28
          BevelInner = bvLowered
          BevelOuter = bvLowered
          Color = clWhite
          TabOrder = 0
          Visible = False
          object Label2: TLabel
            Left = 8
            Top = 6
            Width = 48
            Height = 16
            Caption = 'Label2'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlue
            Font.Height = -15
            Font.Name = 'MS Sans Serif'
            Font.Style = [fsBold]
            ParentFont = False
          end
        end
        object Panel1: TPanel
          Left = 300
          Top = 20
          Width = 150
          Height = 28
          BevelInner = bvLowered
          BevelOuter = bvLowered
          Color = clWhite
          TabOrder = 1
          Visible = False
          object Label1: TLabel
            Left = 8
            Top = 6
            Width = 48
            Height = 16
            Caption = 'Label1'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlue
            Font.Height = -15
            Font.Name = 'MS Sans Serif'
            Font.Style = [fsBold]
            ParentFont = False
          end
        end
        object Copy1: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          TabOrder = 2
          OnClick = CopytoClipboard1Click
        end
        object DistributionReplot: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          TabOrder = 3
          OnClick = HistogrammReplotClick
        end
      end
      object RadioGroup1: TRadioGroup
        Left = 0
        Top = 65
        Width = 130
        Height = 533
        Align = alLeft
        Caption = 'Boundary-Parameters ...'
        TabOrder = 1
        OnEnter = HistogrammReplotClick
      end
      object RadioGroup2: TRadioGroup
        Left = 846
        Top = 65
        Width = 130
        Height = 533
        Align = alRight
        Caption = 'Plot-Parameters ...'
        TabOrder = 2
        OnClick = HistogrammReplotClick
        OnEnter = HistogrammReplotClick
      end
      object GroupBox1: TGroupBox
        Left = 0
        Top = 598
        Width = 976
        Height = 111
        Align = alBottom
        TabOrder = 3
        object GroupBox7: TGroupBox
          Left = 152
          Top = 24
          Width = 129
          Height = 65
          Caption = 'Number of Columns'
          TabOrder = 1
          object Edit4: TEdit
            Left = 24
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'Edit4'
          end
        end
        object GroupBox6: TGroupBox
          Left = 8
          Top = 24
          Width = 129
          Height = 65
          Caption = 'Boundary'
          TabOrder = 0
          object Edit2: TEdit
            Left = 24
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'Edit2'
          end
        end
        object GroupBox2: TGroupBox
          Left = 296
          Top = 24
          Width = 345
          Height = 65
          Caption = 'Min/Max-Values'
          TabOrder = 2
          object Min_Wert: TEdit
            Left = 16
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'Min_Wert'
          end
          object Max_Wert: TEdit
            Left = 104
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 1
            Text = 'Max_Wert'
          end
          object UseMinMax: TButton
            Left = 288
            Top = 24
            Width = 41
            Height = 21
            Caption = 'Use'
            TabOrder = 3
            OnClick = UseMinMaxClick
          end
          object Max_Schubladen: TEdit
            Left = 192
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 2
            Text = 'Max_Schubladen'
          end
        end
      end
      object Chart1: TChart
        Left = 130
        Top = 65
        Width = 716
        Height = 533
        BackWall.Color = clWhite
        Foot.Alignment = taLeftJustify
        Foot.Font.Color = clBlack
        Foot.Font.Height = -13
        Foot.Font.Style = []
        Foot.Text.Strings = (
          'Mittelwert: ;Standarbabw.: ')
        Foot.Visible = False
        LeftWall.Color = 13816530
        Legend.Shadow.HorizSize = 0
        Legend.Shadow.VertSize = 0
        Legend.Visible = False
        Title.Alignment = taRightJustify
        Title.Font.Color = clBlack
        Title.Font.Height = -13
        Title.Text.Strings = (
          'Mittelwert: ;Standarbabweichung: ')
        Title.Visible = False
        BottomAxis.Grid.Visible = False
        BottomAxis.LabelsFormat.Font.Height = -19
        BottomAxis.MinorTicks.Visible = False
        BottomAxis.Title.Caption = 'Plot-Parameter'
        BottomAxis.Title.Font.Height = -21
        BottomAxis.TitleSize = 1
        Chart3DPercent = 50
        DepthAxis.Grid.Visible = False
        DepthAxis.Ticks.Visible = False
        LeftAxis.Grid.Visible = False
        LeftAxis.LabelsFormat.Font.Height = -19
        LeftAxis.MinorTicks.Visible = False
        LeftAxis.TicksInner.Visible = False
        LeftAxis.Title.Caption = 'Anzahl'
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
        BevelOuter = bvNone
        BorderWidth = 15
        Color = clWhite
        TabOrder = 4
        DefaultCanvas = 'TGDIPlusCanvas'
        ColorPaletteIndex = 13
        object Series1: TAreaSeries
          Legend.Visible = False
          Marks.BackColor = 4227072
          Marks.Color = 4227072
          PercentFormat = '##0.##,%'
          SeriesColor = 855551
          ShowInLegend = False
          AreaChartBrush.Color = clGray
          AreaChartBrush.BackColor = clDefault
          AreaLinesPen.Visible = False
          DrawArea = True
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          Pointer.Visible = False
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object Series2: TAreaSeries
          Legend.Visible = False
          PercentFormat = '##0.##,%'
          SeriesColor = 12434431
          ShowInLegend = False
          AreaChartBrush.Color = clGray
          AreaChartBrush.BackColor = clDefault
          AreaLinesPen.Visible = False
          DrawArea = True
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          Pointer.Visible = False
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object Series3: TAreaSeries
          SeriesColor = clBlue
          AreaChartBrush.Color = clGray
          AreaChartBrush.BackColor = clDefault
          AreaLinesPen.Visible = False
          DrawArea = True
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          Pointer.Visible = False
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object Series4: TAreaSeries
          PercentFormat = '##0.##,%'
          SeriesColor = 16760767
          AreaChartBrush.Color = clGray
          AreaChartBrush.BackColor = clDefault
          AreaLinesPen.Visible = False
          DrawArea = True
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          Pointer.Visible = False
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object Series5: TAreaSeries
          SeriesColor = 2480705
          AreaChartBrush.Color = clGray
          AreaChartBrush.BackColor = clDefault
          AreaLinesPen.Visible = False
          DrawArea = True
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          Pointer.Visible = False
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object Series6: TAreaSeries
          PercentFormat = '##0.##,%'
          SeriesColor = 10873791
          AreaChartBrush.Color = clGray
          AreaChartBrush.BackColor = clDefault
          AreaLinesPen.Visible = False
          DrawArea = True
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          Pointer.Visible = False
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
        object Series11: TBarSeries
          Legend.Visible = False
          Marks.Visible = False
          Marks.BackColor = 4227072
          Marks.Callout.Length = 8
          Marks.Color = 4227072
          PercentFormat = '##0.##,%'
          SeriesColor = 855551
          ShowInLegend = False
          MultiBar = mbNone
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Balken'
          YValues.Order = loNone
        end
        object Series12: TBarSeries
          Legend.Visible = False
          Marks.Visible = False
          Marks.Callout.Length = 8
          PercentFormat = '##0.##,%'
          SeriesColor = 12434431
          ShowInLegend = False
          MultiBar = mbNone
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Balken'
          YValues.Order = loNone
        end
        object Series13: TBarSeries
          Marks.Visible = False
          Marks.Callout.Length = 8
          SeriesColor = clBlue
          MultiBar = mbNone
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Balken'
          YValues.Order = loNone
        end
        object Series14: TBarSeries
          Marks.Visible = False
          Marks.Callout.Length = 8
          PercentFormat = '##0.##,%'
          SeriesColor = 16760767
          MultiBar = mbNone
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Balken'
          YValues.Order = loNone
        end
        object Series15: TBarSeries
          Marks.Visible = False
          Marks.Callout.Length = 8
          SeriesColor = 2480705
          MultiBar = mbNone
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Balken'
          YValues.Order = loNone
        end
        object Series16: TBarSeries
          Marks.Visible = False
          Marks.Callout.Length = 8
          PercentFormat = '##0.##,%'
          SeriesColor = 10873791
          MultiBar = mbNone
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Balken'
          YValues.Order = loNone
        end
      end
      object Button4: TButton
        Left = 160
        Top = 16
        Width = 60
        Height = 40
        Caption = 'Clear all'
        TabOrder = 5
        OnClick = ClearSensitivityClick
      end
    end
    object ParameterVariation: TTabSheet
      Caption = 'Parameter Variation'
      ImageIndex = 3
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object Panel4: TPanel
        Left = 240
        Top = 65
        Width = 376
        Height = 534
        Align = alClient
        BevelInner = bvRaised
        BevelOuter = bvLowered
        Caption = 'Panel3'
        TabOrder = 0
        object Memo2: TMemo
          Left = 2
          Top = 388
          Width = 372
          Height = 144
          Align = alBottom
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
          ScrollBars = ssVertical
          TabOrder = 0
          Visible = False
        end
        object Chart2: TChart
          Left = 2
          Top = 2
          Width = 372
          Height = 386
          BackWall.Color = clWhite
          Foot.Alignment = taLeftJustify
          Foot.Font.Color = clBlack
          Foot.Font.Height = -13
          Foot.Font.Style = []
          Foot.Text.Strings = (
            'Mittelwert: ;Standarbabw.: ')
          Foot.Visible = False
          LeftWall.Color = 13816530
          Legend.Shadow.HorizSize = 0
          Legend.Shadow.VertSize = 0
          Legend.Visible = False
          Title.Alignment = taRightJustify
          Title.Font.Color = clBlack
          Title.Font.Height = -13
          Title.Text.Strings = (
            'Mittelwert: ;Standarbabweichung: ')
          Title.Visible = False
          BottomAxis.AxisValuesFormat = '#,##0.######'
          BottomAxis.Grid.Visible = False
          BottomAxis.LabelsFormat.Font.Height = -19
          BottomAxis.MinorTicks.Visible = False
          BottomAxis.Title.Caption = 'X-Axis Parameter'
          BottomAxis.Title.Font.Height = -21
          BottomAxis.TitleSize = 1
          Chart3DPercent = 50
          DepthAxis.Grid.Visible = False
          DepthAxis.Ticks.Visible = False
          LeftAxis.AxisValuesFormat = '#,##0.######'
          LeftAxis.Grid.Visible = False
          LeftAxis.LabelsFormat.Font.Height = -19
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
          BevelOuter = bvNone
          BorderWidth = 15
          Color = clWhite
          TabOrder = 1
          Visible = False
          DefaultCanvas = 'TGDIPlusCanvas'
          ColorPaletteIndex = 13
          object Series7: TPointSeries
            PercentFormat = '##0.##,%'
            SeriesColor = clRed
            Title = 'SeriesBlau'
            ClickableLine = False
            Pointer.Brush.Color = clBlue
            Pointer.HorizSize = 3
            Pointer.InflateMargins = True
            Pointer.Pen.Visible = False
            Pointer.Style = psRectangle
            Pointer.VertSize = 3
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
          object Series9: TPointSeries
            PercentFormat = '##0.##,%'
            SeriesColor = clRed
            Title = 'SeriesRot'
            ClickableLine = False
            Pointer.Brush.Color = clRed
            Pointer.HorizSize = 3
            Pointer.InflateMargins = True
            Pointer.Pen.Visible = False
            Pointer.Style = psRectangle
            Pointer.VertSize = 3
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
          object Series10: TPointSeries
            PercentFormat = '##0.##,%'
            SeriesColor = clRed
            Title = 'SeriesGruen'
            ClickableLine = False
            Pointer.Brush.Color = clLime
            Pointer.HorizSize = 3
            Pointer.InflateMargins = True
            Pointer.Pen.Visible = False
            Pointer.Style = psRectangle
            Pointer.VertSize = 3
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
          object Series8: TPointSeries
            SeriesColor = clGreen
            ClickableLine = False
            Pointer.HorizSize = 6
            Pointer.InflateMargins = True
            Pointer.Pen.Width = 2
            Pointer.Style = psCircle
            Pointer.VertSize = 6
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
          object Series17: TLineSeries
            PercentFormat = '##0.##,%'
            SeriesColor = clGray
            Title = 'ReferenceSeries'
            Brush.BackColor = clDefault
            LinePen.Color = clGray
            LinePen.Style = psDot
            Pointer.HorizSize = 2
            Pointer.InflateMargins = True
            Pointer.Style = psDiamond
            Pointer.VertSize = 2
            Pointer.Visible = True
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
          object Series18: TLineSeries
            PercentFormat = '##0.##,%'
            SeriesColor = clBlue
            Title = 'RecalcSeries'
            Brush.BackColor = clDefault
            LinePen.Color = clGray
            Pointer.HorizSize = 3
            Pointer.InflateMargins = True
            Pointer.Pen.Color = clBlue
            Pointer.Style = psCircle
            Pointer.VertSize = 3
            Pointer.Visible = True
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
          object Series19: TLineSeries
            PercentFormat = '##0.##,%'
            SeriesColor = clRed
            Title = 'RecalcSeriesRef'
            Brush.BackColor = clDefault
            LinePen.Color = clGray
            Pointer.HorizSize = 3
            Pointer.InflateMargins = True
            Pointer.Pen.Color = clRed
            Pointer.Style = psCircle
            Pointer.VertSize = 3
            Pointer.Visible = True
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Y'
            YValues.Order = loNone
          end
        end
      end
      object GroupBox9: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 1
        object Button2: TButton
          Left = 312
          Top = 20
          Width = 97
          Height = 28
          Caption = '-> Replot ->'
          Enabled = False
          TabOrder = 0
          Visible = False
          OnClick = PlotLoadSlipBtnClick
        end
        object Button3: TButton
          Left = 160
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Clear all'
          Enabled = False
          TabOrder = 1
          OnClick = ClearSensitivityClick
        end
        object Copy4: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          Enabled = False
          TabOrder = 2
          OnClick = Copy4Click
        end
        object DoButton: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          Enabled = False
          TabOrder = 3
          OnClick = DoButtonClick
        end
        object SensitivityButton2: TButton
          Left = 528
          Top = 20
          Width = 81
          Height = 28
          Caption = '-> Sensitivity <-'
          TabOrder = 4
          Visible = False
          OnClick = SensitivityWithInterpolation
        end
        object AnzahlParameterRadioGroup: TRadioGroup
          Left = 728
          Top = 8
          Width = 120
          Height = 49
          Caption = 'Anzahl-Parameter'
          Enabled = False
          ItemIndex = 0
          Items.Strings = (
            '1 Parameter'
            '2 Parameter')
          TabOrder = 5
          OnClick = AnzahlParameterRadioGroupClick
        end
        object CalculateButton: TButton
          Left = 424
          Top = 20
          Width = 97
          Height = 28
          Caption = '-> Calculate (1) <-'
          TabOrder = 6
          Visible = False
          OnClick = OptimizationWithCorrelationAnalysis
        end
        object PlotValuesCheckBox: TCheckBox
          Left = 872
          Top = 12
          Width = 81
          Height = 25
          Caption = 'Plot Values'
          TabOrder = 7
          Visible = False
        end
        object ValidateCheckBox: TCheckBox
          Left = 872
          Top = 32
          Width = 81
          Height = 25
          Caption = 'Validate'
          TabOrder = 8
          Visible = False
        end
      end
      object Parameter_Y_Achse: TRadioGroup
        Left = 616
        Top = 65
        Width = 120
        Height = 534
        Align = alRight
        Caption = 'Parameter (Y-Axis):'
        TabOrder = 2
        OnClick = Optimization_ParameterClick
      end
      object Parameter_X_Achse: TRadioGroup
        Left = 856
        Top = 65
        Width = 120
        Height = 534
        Align = alRight
        Caption = 'Parameter (X-Axis):'
        TabOrder = 3
        OnClick = Optimization_ParameterClick
      end
      object GroupBox16: TGroupBox
        Left = 0
        Top = 599
        Width = 976
        Height = 110
        Align = alBottom
        TabOrder = 4
        object GroupBox18: TGroupBox
          Left = 156
          Top = 24
          Width = 145
          Height = 65
          Caption = 'Y-Axis Min/Max-Values'
          TabOrder = 0
          object Opti_YAxis_Min: TEdit
            Left = 16
            Top = 24
            Width = 55
            Height = 21
            TabOrder = 0
            Text = 'Opti_YAxis_Min'
          end
          object Opti_YAxis_Max: TEdit
            Left = 80
            Top = 24
            Width = 55
            Height = 21
            TabOrder = 1
            Text = 'Opti_YAxis_Max'
          end
        end
        object GroupBox17: TGroupBox
          Left = 308
          Top = 24
          Width = 145
          Height = 65
          Caption = 'X-Axis Min/Max-Values'
          TabOrder = 1
          object Opti_XAxis_Min: TEdit
            Left = 16
            Top = 24
            Width = 55
            Height = 21
            TabOrder = 0
            Text = 'Opti_XAxis_Min'
          end
          object Opti_XAxis_Max: TEdit
            Left = 80
            Top = 24
            Width = 55
            Height = 21
            TabOrder = 1
            Text = 'Opti_XAxis_Max'
          end
        end
        object GroupBox19: TGroupBox
          Left = 8
          Top = 12
          Width = 145
          Height = 90
          Caption = 'Plane Min/Max-Values'
          TabOrder = 2
          object Opti_Plane_Min: TEdit
            Left = 16
            Top = 24
            Width = 55
            Height = 21
            TabOrder = 0
            Text = 'Opti_Plane_Min'
          end
          object Opti_Plane_Max: TEdit
            Left = 80
            Top = 24
            Width = 55
            Height = 21
            TabOrder = 1
            Text = 'Opti_Plane_Max'
          end
          object Set_min_max: TButton
            Left = 32
            Top = 58
            Width = 89
            Height = 21
            Caption = 'Set min/max'
            TabOrder = 2
            OnClick = Set_min_maxClick
          end
        end
        object Accuracy: TGroupBox
          Left = 755
          Top = 12
          Width = 198
          Height = 90
          Caption = 'Accuracy'
          TabOrder = 3
          object ScrollBar11: TScrollBar
            Left = 35
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Max = 50
            Min = 3
            PageSize = 0
            Position = 15
            TabOrder = 0
            OnChange = DoButtonClick
          end
          object ScrollBar12: TScrollBar
            Left = 12
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Max = 50
            Min = 2
            PageSize = 0
            Position = 3
            TabOrder = 1
            OnChange = DoButtonClick
          end
          object AccuracyChart: TChart
            Left = 62
            Top = 10
            Width = 129
            Height = 76
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Visible = False
            MarginBottom = 15
            MarginLeft = 0
            MarginTop = 15
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              'Mittelwert: ;Standarbabweichung: ')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -8
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.TickLength = 1
            BottomAxis.Title.Caption = 'number of sup.-points'
            BottomAxis.Title.Font.Height = -9
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            DepthAxis.Title.Font.Height = -7
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -8
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TickLength = 2
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'mean dist.'
            LeftAxis.Title.Font.Height = -9
            RightAxis.Grid.Visible = False
            RightAxis.MinorTicks.Visible = False
            TopAxis.Grid.Visible = False
            View3D = False
            View3DOptions.Elevation = 324
            View3DOptions.HorizOffset = 9
            View3DOptions.VertOffset = 5
            View3DOptions.Zoom = 93
            BevelInner = bvRaised
            BevelOuter = bvLowered
            Color = clWhite
            TabOrder = 2
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object AccuracySeries1: TPointSeries
              PercentFormat = '##0.##,%'
              SeriesColor = clWhite
              ClickableLine = False
              Pointer.HorizSize = 2
              Pointer.InflateMargins = True
              Pointer.Pen.Color = clRed
              Pointer.Style = psRectangle
              Pointer.VertSize = 2
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
        object Zoom: TGroupBox
          Left = 680
          Top = 12
          Width = 70
          Height = 90
          Caption = 'Zoom'
          TabOrder = 4
          object ScrollBar10: TScrollBar
            Left = 35
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 0
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar9: TScrollBar
            Left = 12
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            Position = 10
            TabOrder = 1
            OnChange = PlotLoadSlipBtnClick
          end
        end
        object Legend: TGroupBox
          Left = 462
          Top = 12
          Width = 213
          Height = 90
          Caption = 'Position of Legend'
          Color = clBtnFace
          ParentColor = False
          TabOrder = 5
          Visible = False
          object ScrollBar3: TScrollBar
            Left = 96
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 0
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar4: TScrollBar
            Left = 112
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 1
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar7: TScrollBar
            Left = 133
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 2
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar8: TScrollBar
            Left = 149
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 3
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar13: TScrollBar
            Left = 173
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 4
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar14: TScrollBar
            Left = 189
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 5
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar1: TScrollBar
            Left = 16
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 6
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar2: TScrollBar
            Left = 32
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 7
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar5: TScrollBar
            Left = 53
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 8
            OnChange = PlotLoadSlipBtnClick
          end
          object ScrollBar6: TScrollBar
            Left = 69
            Top = 16
            Width = 12
            Height = 65
            Kind = sbVertical
            Min = -100
            PageSize = 0
            TabOrder = 9
            OnChange = PlotLoadSlipBtnClick
          end
        end
      end
      object Optimization_Parameter: TRadioGroup
        Left = 0
        Top = 65
        Width = 120
        Height = 534
        Align = alLeft
        Caption = 'Optimization-Param.:'
        TabOrder = 5
        OnClick = Optimization_ParameterClick
      end
      object OutputYAxisRadioGroup: TRadioGroup
        Left = 120
        Top = 65
        Width = 120
        Height = 534
        Align = alLeft
        Caption = 'Parameter (Y-Axis):'
        TabOrder = 6
        OnClick = OutputYAxisRadioGroupClick
      end
      object OutputXAxisRadioGroup: TRadioGroup
        Left = 736
        Top = 65
        Width = 120
        Height = 534
        Align = alRight
        Caption = 'Parameter (X-Axis):'
        TabOrder = 7
        OnClick = OutputXAxisRadioGroupClick
      end
    end
    object Optimisation: TTabSheet
      Caption = 'Optimisation'
      ImageIndex = 4
      object DOELeftPanel: TPanel
        Left = 0
        Top = 65
        Width = 161
        Height = 644
        Align = alLeft
        BevelOuter = bvNone
        TabOrder = 0
        object ExperimenceResultsGroupBox: TGroupBox
          Left = 0
          Top = 0
          Width = 161
          Height = 170
          Align = alTop
          Caption = 'Experience-Result:'
          TabOrder = 0
          object Panel7: TPanel
            Left = 32
            Top = 28
            Width = 96
            Height = 117
            BevelInner = bvLowered
            BevelOuter = bvLowered
            Color = clWhite
            TabOrder = 0
            object ExPLabel: TLabel
              Left = 10
              Top = 14
              Width = 76
              Height = 20
              Caption = 'ExPLabel'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clBlue
              Font.Height = -17
              Font.Name = 'MS Sans Serif'
              Font.Style = [fsBold]
              ParentFont = False
            end
            object ExPValue: TLabel
              Left = 16
              Top = 38
              Width = 68
              Height = 16
              Caption = 'ExPValue'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clBlue
              Font.Height = -15
              Font.Name = 'MS Sans Serif'
              Font.Style = [fsBold]
              ParentFont = False
            end
            object LoOValue: TLabel
              Left = 16
              Top = 86
              Width = 69
              Height = 16
              Caption = 'LoOValue'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clMoneyGreen
              Font.Height = -15
              Font.Name = 'MS Sans Serif'
              Font.Style = [fsBold]
              ParentFont = False
              Visible = False
            end
            object LoOLabel: TLabel
              Left = 10
              Top = 62
              Width = 78
              Height = 20
              Caption = 'LoOLabel'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clMoneyGreen
              Font.Height = -17
              Font.Name = 'MS Sans Serif'
              Font.Style = [fsBold]
              ParentFont = False
              Visible = False
            end
          end
        end
        object ExperimenceParaGroupBox: TRadioGroup
          Left = 0
          Top = 170
          Width = 161
          Height = 384
          Align = alClient
          Caption = 'Experience-Parameter:'
          TabOrder = 1
          OnClick = ExperienceParaGroupBoxClick
        end
        object GroupBox22: TGroupBox
          Left = 0
          Top = 554
          Width = 161
          Height = 90
          Align = alBottom
          Caption = 'Accuracy'
          TabOrder = 2
          object ExAccuracyScrollBar: TScrollBar
            Left = 8
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Max = 50
            Min = 3
            PageSize = 0
            Position = 3
            TabOrder = 0
            OnChange = ExperienceParaGroupBoxClick
          end
          object AccuracyChart3: TChart
            Left = 32
            Top = 16
            Width = 121
            Height = 70
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Visible = False
            MarginBottom = 15
            MarginLeft = 0
            MarginTop = 15
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              'Mittelwert: ;Standarbabweichung: ')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -8
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.TickLength = 1
            BottomAxis.Title.Caption = 'number of sup.-points'
            BottomAxis.Title.Font.Height = -9
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            DepthAxis.Title.Font.Height = -7
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -8
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TickLength = 2
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'mean dist.'
            LeftAxis.Title.Font.Height = -9
            RightAxis.Grid.Visible = False
            RightAxis.MinorTicks.Visible = False
            TopAxis.Grid.Visible = False
            View3D = False
            View3DOptions.Elevation = 324
            View3DOptions.HorizOffset = 9
            View3DOptions.VertOffset = 5
            View3DOptions.Zoom = 93
            BevelInner = bvRaised
            BevelOuter = bvLowered
            Color = clWhite
            TabOrder = 1
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object ExAccuracySeries: TPointSeries
              PercentFormat = '##0.##,%'
              SeriesColor = clWhite
              Title = 'AccuracySeries2'
              ClickableLine = False
              Pointer.HorizSize = 2
              Pointer.InflateMargins = True
              Pointer.Pen.Color = clRed
              Pointer.Style = psRectangle
              Pointer.VertSize = 2
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
      end
      object GroupBox8: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 1
        DesignSize = (
          976
          65)
        object Copy5: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          TabOrder = 0
          OnClick = Copy5Click
        end
        object ExReplot: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          TabOrder = 1
          OnClick = ExperienceParaGroupBoxClick
        end
        object ClearAll: TButton
          Left = 160
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Clear All'
          TabOrder = 2
          OnClick = ClearAllClick
        end
        object ShowGridCheckBox1: TCheckBox
          Left = 504
          Top = 16
          Width = 97
          Height = 25
          Anchors = [akTop, akRight]
          Caption = 'Show Grid'
          Checked = True
          State = cbChecked
          TabOrder = 3
        end
        object ScaleAxes: TButton
          Left = 688
          Top = 24
          Width = 75
          Height = 25
          Anchors = [akTop, akRight]
          Caption = 'ScaleAxes'
          TabOrder = 4
          OnClick = ScaleAxesClick
        end
        object OptimisationProgressGroupBox: TGroupBox
          Left = 792
          Top = 8
          Width = 145
          Height = 49
          Anchors = [akTop, akRight]
          Caption = 'Progress'
          TabOrder = 5
          object OptimisationProgressBar: TProgressBar
            Left = 24
            Top = 21
            Width = 97
            Height = 16
            TabOrder = 0
          end
        end
        object PlotSuppPointsCheckBox1: TCheckBox
          Left = 504
          Top = 36
          Width = 177
          Height = 25
          Anchors = [akTop, akRight]
          Caption = 'Plot Supporting Points of Focus'
          TabOrder = 6
        end
      end
      object InputParaGroupBox: TGroupBox
        Left = 161
        Top = 65
        Width = 815
        Height = 644
        Align = alClient
        Caption = 'Input-Parameters:'
        TabOrder = 2
        object LegendenChart: TChart
          Left = 10
          Top = 30
          Width = 20
          Height = 440
          BackWall.Brush.Style = bsClear
          Title.Text.Strings = (
            'TChart')
          Title.Visible = False
          Title.AdjustFrame = False
          BottomAxis.Visible = False
          LeftAxis.Axis.Visible = False
          LeftAxis.Title.Caption = 'Legende'
          RightAxis.Visible = False
          TopAxis.Visible = False
          View3DWalls = False
          Color = clWhite
          TabOrder = 0
          Visible = False
          DefaultCanvas = 'TGDIPlusCanvas'
          ColorPaletteIndex = 13
        end
      end
    end
    object Sensitivity: TTabSheet
      Caption = 'Sensitivity'
      ImageIndex = 1
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object RadioGroupSensitivityParameters: TRadioGroup
        Left = 0
        Top = 65
        Width = 130
        Height = 533
        Align = alLeft
        Caption = 'Sensitivity-Parameters ...'
        TabOrder = 0
        OnClick = SetMinMaxMeanSensiClick
      end
      object RadioGroupOutputParameters: TRadioGroup
        Left = 846
        Top = 65
        Width = 130
        Height = 533
        Align = alRight
        Caption = 'Output-Parameters ...'
        TabOrder = 1
      end
      object GroupBox3: TGroupBox
        Left = 0
        Top = 598
        Width = 976
        Height = 111
        Align = alBottom
        TabOrder = 2
        object GroupBox5: TGroupBox
          Left = 408
          Top = 24
          Width = 257
          Height = 65
          Caption = 'Y-Axis Min/Max-Values'
          TabOrder = 0
          object Sens_Min_Wert_YAxis: TEdit
            Left = 16
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 0
            Text = 'Sens_Min_Wert_YAxis'
          end
          object Sens_Max_Wert_YAxis: TEdit
            Left = 104
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 1
            Text = 'Sens_Max_Wert_YAxis'
          end
          object Button1: TButton
            Left = 200
            Top = 24
            Width = 41
            Height = 21
            Caption = 'Use'
            TabOrder = 2
            OnClick = Button1Click
          end
        end
        object GroupBox20: TGroupBox
          Left = 768
          Top = 12
          Width = 185
          Height = 90
          Caption = 'Accuracy'
          TabOrder = 1
          object ScrollBar15: TScrollBar
            Left = 16
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Max = 50
            Min = 3
            PageSize = 0
            Position = 3
            TabOrder = 0
            Visible = False
            OnChange = ReplotSensitivityClick
          end
          object AccuracyChart2: TChart
            Left = 45
            Top = 10
            Width = 129
            Height = 76
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Visible = False
            MarginBottom = 15
            MarginLeft = 0
            MarginTop = 15
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              'Mittelwert: ;Standarbabweichung: ')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -8
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.TickLength = 1
            BottomAxis.Title.Caption = 'number of sup.-points'
            BottomAxis.Title.Font.Height = -9
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            DepthAxis.Title.Font.Height = -7
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -8
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TickLength = 2
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'mean dist.'
            LeftAxis.Title.Font.Height = -9
            RightAxis.Grid.Visible = False
            RightAxis.MinorTicks.Visible = False
            TopAxis.Grid.Visible = False
            View3D = False
            View3DOptions.Elevation = 324
            View3DOptions.HorizOffset = 9
            View3DOptions.VertOffset = 5
            View3DOptions.Zoom = 93
            BevelInner = bvRaised
            BevelOuter = bvLowered
            Color = clWhite
            TabOrder = 1
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object AccuracySeries2: TPointSeries
              PercentFormat = '##0.##,%'
              SeriesColor = clWhite
              Title = 'AccuracySeries2'
              ClickableLine = False
              Pointer.HorizSize = 2
              Pointer.InflateMargins = True
              Pointer.Pen.Color = clRed
              Pointer.Style = psRectangle
              Pointer.VertSize = 2
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
        object GroupBox21: TGroupBox
          Left = 8
          Top = 24
          Width = 393
          Height = 65
          Caption = 'Mean/Min/Max-Values'
          TabOrder = 2
          object Min_Value_Sensi: TEdit
            Left = 152
            Top = 24
            Width = 65
            Height = 21
            TabOrder = 0
            Text = 'Min_Value_Sensi'
          end
          object Max_Value_Sensi: TEdit
            Left = 224
            Top = 24
            Width = 65
            Height = 21
            TabOrder = 1
            Text = 'Max_Value_Sensi'
          end
          object UseMeanSensi: TButton
            Left = 296
            Top = 24
            Width = 41
            Height = 21
            Caption = 'Use'
            TabOrder = 3
            OnClick = UseMeanSensiClick
          end
          object Mean_Value_Sensi: TEdit
            Left = 8
            Top = 24
            Width = 81
            Height = 21
            TabOrder = 2
            Text = 'Mean_Value_Sensi'
          end
          object ResetMeanSensi: TButton
            Left = 344
            Top = 24
            Width = 41
            Height = 21
            Caption = 'Reset'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clRed
            Font.Height = -12
            Font.Name = 'MS Sans Serif'
            Font.Style = [fsBold]
            ParentFont = False
            TabOrder = 4
            OnClick = ResetMeanSensiClick
          end
          object Toler_Value_Sensi: TEdit
            Left = 104
            Top = 24
            Width = 41
            Height = 21
            TabOrder = 5
            Text = 'Toler_Value_Sensi'
            OnChange = Toler_Value_SensiChange
          end
        end
      end
      object GroupBox12: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 3
        object ReplotSensitivity: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          Enabled = False
          TabOrder = 0
          OnClick = ReplotSensitivityClick
        end
        object ClearSensitivity: TButton
          Left = 160
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Clear all'
          TabOrder = 1
          OnClick = ClearSensitivityClick
        end
        object PlotValueCheckBox2: TCheckBox
          Left = 832
          Top = 12
          Width = 121
          Height = 25
          Caption = 'Plot Output Values'
          TabOrder = 2
        end
        object UseEqualizerCheckBox1: TCheckBox
          Left = 832
          Top = 32
          Width = 105
          Height = 25
          Caption = 'Use Equalizer'
          TabOrder = 3
        end
        object Copy2: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          TabOrder = 4
          OnClick = Copy2Click
        end
      end
      object Panel3: TPanel
        Left = 130
        Top = 65
        Width = 716
        Height = 533
        Align = alClient
        Caption = 'Panel3'
        TabOrder = 4
        object SensitivityChart1: TChart
          Left = 1
          Top = 1
          Width = 714
          Height = 354
          BackWall.Color = clWhite
          Foot.Alignment = taLeftJustify
          Foot.Font.Color = clBlack
          Foot.Font.Height = -13
          Foot.Font.Style = []
          Foot.Text.Strings = (
            'Mittelwert: ;Standarbabw.: ')
          Foot.Visible = False
          LeftWall.Color = 13816530
          Legend.Shadow.HorizSize = 0
          Legend.Shadow.VertSize = 0
          Title.Alignment = taRightJustify
          Title.Font.Color = clBlack
          Title.Font.Height = -13
          Title.Text.Strings = (
            'Mittelwert: ;Standarbabweichung: ')
          Title.Visible = False
          BottomAxis.Grid.Visible = False
          BottomAxis.LabelsFormat.Font.Height = -19
          BottomAxis.LabelStyle = talValue
          BottomAxis.MinorTicks.Visible = False
          BottomAxis.Title.Font.Height = -13
          BottomAxis.TitleSize = 1
          Chart3DPercent = 50
          DepthAxis.Grid.Visible = False
          DepthAxis.Ticks.Visible = False
          LeftAxis.ExactDateTime = False
          LeftAxis.Increment = 0.010000000000000000
          LeftAxis.LabelsFormat.Font.Height = -19
          LeftAxis.MinorTicks.Visible = False
          LeftAxis.TicksInner.Visible = False
          LeftAxis.Title.Caption = 'Sensitivity'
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
          BevelOuter = bvNone
          Color = clWhite
          TabOrder = 0
          DefaultCanvas = 'TGDIPlusCanvas'
          ColorPaletteIndex = 13
          object SensitivitySeries2: TBarSeries
            Marks.Visible = False
            Marks.BackColor = 4227072
            Marks.Callout.Length = 8
            Marks.Color = 4227072
            PercentFormat = '##0.##,%'
            SeriesColor = clRed
            Title = 'min-value'
            BarWidthPercent = 50
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Balken'
            YValues.Order = loNone
          end
          object SensitivitySeries1: TBarSeries
            Marks.Visible = False
            Marks.Callout.Length = 8
            PercentFormat = '##0.##,%'
            SeriesColor = clBlue
            Title = 'max-value'
            BarWidthPercent = 50
            XValues.Name = 'X'
            XValues.Order = loAscending
            YValues.Name = 'Balken'
            YValues.Order = loNone
          end
        end
        object SensitivityMemo1: TMemo
          Left = 1
          Top = 355
          Width = 714
          Height = 177
          Align = alBottom
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
          ScrollBars = ssVertical
          TabOrder = 1
        end
      end
    end
    object ValidateTestParameters: TTabSheet
      Caption = 'Validation'
      ImageIndex = 6
      object GroupBox24: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 0
        DesignSize = (
          976
          65)
        object Copy7: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          TabOrder = 0
          OnClick = Copy7Click
        end
        object ValidateReplot: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          Enabled = False
          TabOrder = 1
          OnClick = ValidateReplotClick
        end
        object ClearAll7: TButton
          Left = 160
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Clear All'
          TabOrder = 2
          OnClick = ClearAll7Click
        end
        object NumberOfTrainingDataGroupBox: TGroupBox
          Left = 488
          Top = 8
          Width = 473
          Height = 49
          Anchors = [akTop, akRight]
          Caption = 'Number of Training-Data'
          TabOrder = 3
          object KeepReferenceButton: TSpeedButton
            Left = 224
            Top = 16
            Width = 97
            Height = 25
            Caption = 'Keep Reference'
            OnClick = KeepReferenceButtonClick
          end
          object NumberOfTrainingData: TEdit
            Left = 24
            Top = 18
            Width = 73
            Height = 21
            TabOrder = 0
            Text = 'NumberOfTrainingData'
          end
          object LearnProgressButton: TButton
            Left = 120
            Top = 16
            Width = 97
            Height = 25
            Caption = 'Learning-Progress'
            Enabled = False
            TabOrder = 1
            OnClick = LearnProgressButtonClick
          end
          object ValidationProgressBar1: TProgressBar
            Left = 344
            Top = 20
            Width = 97
            Height = 16
            TabOrder = 2
          end
        end
        object ErrorType: TRadioGroup
          Left = 312
          Top = 8
          Width = 161
          Height = 49
          Caption = 'Error-Type'
          Columns = 2
          ItemIndex = 2
          Items.Strings = (
            'RMSE'
            'R2'
            'standard')
          TabOrder = 4
        end
      end
      object ValiLeftPanel: TPanel
        Left = 0
        Top = 65
        Width = 169
        Height = 644
        Align = alLeft
        BevelOuter = bvNone
        Caption = 'ValiLeftPanel'
        TabOrder = 1
        object ValiParaGroupBox: TRadioGroup
          Left = 0
          Top = 0
          Width = 169
          Height = 554
          Align = alClient
          Caption = 'Experience-Parameter:'
          TabOrder = 0
          OnClick = ValidateReplotClick
        end
        object GroupBox25: TGroupBox
          Left = 0
          Top = 554
          Width = 169
          Height = 90
          Align = alBottom
          Caption = 'Accuracy'
          TabOrder = 1
          object ValiAccuracyScrollBar: TScrollBar
            Left = 8
            Top = 16
            Width = 18
            Height = 65
            Kind = sbVertical
            Max = 50
            Min = 3
            PageSize = 0
            Position = 3
            TabOrder = 0
            OnChange = ValidateReplotClick
          end
          object ValiAccuracyChart: TChart
            Left = 32
            Top = 16
            Width = 121
            Height = 70
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Visible = False
            MarginBottom = 15
            MarginLeft = 0
            MarginTop = 15
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              'Mittelwert: ;Standarbabweichung: ')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -8
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.TickLength = 1
            BottomAxis.Title.Caption = 'number of sup.-points'
            BottomAxis.Title.Font.Height = -9
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            DepthAxis.Title.Font.Height = -7
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -8
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TickLength = 2
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'mean dist.'
            LeftAxis.Title.Font.Height = -9
            RightAxis.Grid.Visible = False
            RightAxis.MinorTicks.Visible = False
            TopAxis.Grid.Visible = False
            View3D = False
            View3DOptions.Elevation = 324
            View3DOptions.HorizOffset = 9
            View3DOptions.VertOffset = 5
            View3DOptions.Zoom = 93
            BevelInner = bvRaised
            BevelOuter = bvLowered
            Color = clWhite
            TabOrder = 1
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object ValiAccuracySeries: TPointSeries
              PercentFormat = '##0.##,%'
              SeriesColor = clWhite
              Title = 'AccuracySeries2'
              ClickableLine = False
              Pointer.HorizSize = 2
              Pointer.InflateMargins = True
              Pointer.Pen.Color = clRed
              Pointer.Style = psRectangle
              Pointer.VertSize = 2
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
      end
      object PageControl2: TPageControl
        Left = 169
        Top = 65
        Width = 807
        Height = 644
        ActivePage = LearningProgressTabSheet1
        Align = alClient
        TabOrder = 2
        object CompareDataTabSheet1: TTabSheet
          Caption = 'Compare'
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object ValidateChart1: TChart
            Left = 0
            Top = 0
            Width = 807
            Height = 629
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.ColorWidth = 10
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Symbol.Width = 10
            Legend.TopPos = 7
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              '')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -19
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.Title.Caption = 'Datenpunkt /-'
            BottomAxis.Title.Font.Height = -21
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -19
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'Y-Achse'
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
            BevelOuter = bvNone
            Color = clWhite
            TabOrder = 0
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object ValiSeries1: TLineSeries
              Marks.Callout.Length = 0
              PercentFormat = '##0.##,%'
              SeriesColor = clBlue
              Title = 'Testdaten (T)'
              Brush.BackColor = clDefault
              Pointer.Brush.Color = clBlue
              Pointer.HorizSize = 3
              Pointer.InflateMargins = True
              Pointer.Pen.Visible = False
              Pointer.Style = psCircle
              Pointer.VertSize = 3
              Pointer.Visible = True
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
            object ValiSeries2: TLineSeries
              Marks.Callout.Length = 0
              PercentFormat = '##0.##,%'
              SeriesColor = clRed
              Title = 'Simulation (S)'
              Brush.BackColor = clDefault
              Pointer.Brush.Color = clRed
              Pointer.HorizSize = 3
              Pointer.InflateMargins = True
              Pointer.Pen.Color = clBlue
              Pointer.Pen.Visible = False
              Pointer.Style = psCircle
              Pointer.VertSize = 3
              Pointer.Visible = True
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
        object DifferenceTabSheet1: TTabSheet
          Caption = 'Difference'
          ImageIndex = 1
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object ValidateChart2: TChart
            Left = 0
            Top = 0
            Width = 807
            Height = 629
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.ColorWidth = 10
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Symbol.Width = 10
            Legend.TopPos = 7
            Legend.Visible = False
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              '')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -19
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.Title.Caption = 'Datenpunkt /-'
            BottomAxis.Title.Font.Height = -21
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -19
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'Y-Achse'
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
            BevelOuter = bvNone
            Color = clWhite
            TabOrder = 0
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object DiffSeries1: TLineSeries
              Marks.Callout.Length = 0
              PercentFormat = '##0.##,%'
              SeriesColor = clGreen
              Title = 'Unterschied (T-S)/T'
              Brush.BackColor = clDefault
              Pointer.Brush.Color = 65408
              Pointer.HorizSize = 3
              Pointer.InflateMargins = True
              Pointer.Pen.Color = clGreen
              Pointer.Style = psCross
              Pointer.VertSize = 3
              Pointer.Visible = True
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
        object LearningProgressTabSheet1: TTabSheet
          Caption = 'Learning-Progress'
          ImageIndex = 2
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object ValidateChart3: TChart
            Left = 0
            Top = 0
            Width = 799
            Height = 616
            BackWall.Color = clWhite
            Foot.Alignment = taLeftJustify
            Foot.Font.Color = clBlack
            Foot.Font.Height = -13
            Foot.Font.Style = []
            Foot.Text.Strings = (
              'Mittelwert: ;Standarbabw.: ')
            Foot.Visible = False
            LeftWall.Color = 13816530
            Legend.ColorWidth = 10
            Legend.Shadow.HorizSize = 0
            Legend.Shadow.VertSize = 0
            Legend.Symbol.Width = 10
            Legend.TopPos = 7
            Legend.Visible = False
            Title.Alignment = taRightJustify
            Title.Font.Color = clBlack
            Title.Font.Height = -13
            Title.Text.Strings = (
              '')
            Title.Visible = False
            BottomAxis.Grid.Visible = False
            BottomAxis.LabelsFormat.Font.Height = -19
            BottomAxis.MinorTicks.Visible = False
            BottomAxis.Title.Caption = 'Datenpunkt /-'
            BottomAxis.Title.Font.Height = -21
            BottomAxis.TitleSize = 1
            Chart3DPercent = 50
            DepthAxis.Grid.Visible = False
            DepthAxis.Ticks.Visible = False
            LeftAxis.Grid.Visible = False
            LeftAxis.LabelsFormat.Font.Height = -19
            LeftAxis.MinorTicks.Visible = False
            LeftAxis.TicksInner.Visible = False
            LeftAxis.Title.Caption = 'Y-Achse'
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
            BevelOuter = bvNone
            Color = clWhite
            TabOrder = 0
            DefaultCanvas = 'TGDIPlusCanvas'
            ColorPaletteIndex = 13
            object LearnSeries1: TLineSeries
              Marks.Callout.Length = 0
              PercentFormat = '##0.##,%'
              SeriesColor = clBlue
              Title = 'Testdaten (T)'
              Brush.BackColor = clDefault
              Pointer.Brush.Color = clBlue
              Pointer.HorizSize = 3
              Pointer.InflateMargins = True
              Pointer.Pen.Visible = False
              Pointer.Style = psCircle
              Pointer.VertSize = 3
              Pointer.Visible = True
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
            object ReferenceLearnSeries1: TLineSeries
              Marks.Callout.Length = 0
              PercentFormat = '##0.##,%'
              SeriesColor = clBlue
              Title = 'Testdaten (T)'
              Brush.BackColor = clDefault
              LinePen.Color = clBlue
              LinePen.Style = psDash
              Pointer.Brush.Color = clBlue
              Pointer.HorizSize = 3
              Pointer.InflateMargins = True
              Pointer.Pen.Visible = False
              Pointer.Style = psCircle
              Pointer.VertSize = 3
              XValues.Name = 'X'
              XValues.Order = loAscending
              YValues.Name = 'Y'
              YValues.Order = loNone
            end
          end
        end
      end
    end
    object RateShaping: TTabSheet
      Caption = 'Rate Shaping'
      ImageIndex = 6
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object GroupBox23: TGroupBox
        Left = 0
        Top = 0
        Width = 976
        Height = 65
        Align = alTop
        TabOrder = 0
        object Copy6: TButton
          Left = 88
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Copy'
          TabOrder = 0
          OnClick = Copy6Click
        end
        object Button5: TButton
          Left = 16
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Replot'
          TabOrder = 1
          OnClick = ReplotAnthillClick
        end
        object LoadRates: TButton
          Left = 160
          Top = 16
          Width = 73
          Height = 40
          Caption = 'LoadRates'
          TabOrder = 2
          OnClick = LoadRates2Click
        end
        object FromEdit1: TEdit
          Left = 272
          Top = 16
          Width = 89
          Height = 21
          TabOrder = 3
          Text = 'FromEdit1'
        end
        object NumberEdit1: TEdit
          Left = 272
          Top = 40
          Width = 89
          Height = 21
          TabOrder = 4
          Text = 'NumberEdit1'
        end
        object ClearRates: TButton
          Left = 496
          Top = 16
          Width = 60
          Height = 40
          Caption = 'Clear all'
          TabOrder = 5
          OnClick = ClearRatesClick
        end
        object RateEdit1: TEdit
          Left = 640
          Top = 16
          Width = 73
          Height = 21
          TabOrder = 6
          Text = 'RateEdit1'
        end
        object iEdit1: TEdit
          Left = 640
          Top = 40
          Width = 73
          Height = 21
          TabOrder = 7
          Text = 'iEdit1'
        end
        object PlotEquaRate: TButton
          Left = 568
          Top = 16
          Width = 49
          Height = 41
          Caption = 'PlotEquaRate'
          TabOrder = 8
          OnClick = PlotEquaRateClick
        end
        object UseEqua: TButton
          Left = 720
          Top = 16
          Width = 57
          Height = 41
          Caption = 'UseEqua'
          TabOrder = 9
          OnClick = UseEquaClick
        end
        object StepEdit1: TEdit
          Left = 376
          Top = 16
          Width = 89
          Height = 21
          TabOrder = 10
          Text = 'StepEdit1'
        end
        object iColorEdit: TEdit
          Left = 872
          Top = 16
          Width = 73
          Height = 21
          TabOrder = 11
          Text = 'iColorEdit'
        end
        object AnzahlColorEdit: TEdit
          Left = 872
          Top = 36
          Width = 73
          Height = 21
          TabOrder = 12
          Text = 'AnzahlColorEdit'
        end
        object HoldCheckBox: TCheckBox
          Left = 792
          Top = 24
          Width = 57
          Height = 25
          Caption = 'Hold'
          Checked = True
          State = cbChecked
          TabOrder = 13
        end
      end
      object RatesChart: TChart
        Left = 0
        Top = 65
        Width = 976
        Height = 644
        BackWall.Color = clWhite
        Foot.Alignment = taLeftJustify
        Foot.Font.Color = clBlack
        Foot.Font.Height = -13
        Foot.Font.Style = []
        Foot.Text.Strings = (
          'Mittelwert: ;Standarbabw.: ')
        Foot.Visible = False
        LeftWall.Color = 13816530
        Legend.Shadow.HorizSize = 0
        Legend.Shadow.VertSize = 0
        Title.Alignment = taRightJustify
        Title.Font.Color = clBlack
        Title.Font.Height = -13
        Title.Text.Strings = (
          '')
        Title.Visible = False
        BottomAxis.Grid.Visible = False
        BottomAxis.LabelsFormat.Font.Height = -19
        BottomAxis.MinorTicks.Visible = False
        BottomAxis.Title.Caption = 'Ansteuerdauer'
        BottomAxis.Title.Font.Height = -21
        BottomAxis.TitleSize = 1
        Chart3DPercent = 50
        DepthAxis.Grid.Visible = False
        DepthAxis.Ticks.Visible = False
        LeftAxis.Grid.Visible = False
        LeftAxis.LabelsFormat.Font.Height = -19
        LeftAxis.MinorTicks.Visible = False
        LeftAxis.TicksInner.Visible = False
        LeftAxis.Title.Caption = 'Einspritzrate '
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
        BevelOuter = bvNone
        Color = clWhite
        TabOrder = 1
        DefaultCanvas = 'TGDIPlusCanvas'
        ColorPaletteIndex = 13
        object LineSeries1: TLineSeries
          PercentFormat = '##0.##,%'
          SeriesColor = clRed
          Title = 'AnthillSeries2'
          Brush.BackColor = clDefault
          LinePen.Style = psDash
          Pointer.InflateMargins = True
          Pointer.Style = psRectangle
          XValues.Name = 'X'
          XValues.Order = loAscending
          YValues.Name = 'Y'
          YValues.Order = loNone
        end
      end
    end
  end
  object OpenDialog1: TOpenDialog
    Left = 880
    Top = 65528
  end
  object MainMenu1: TMainMenu
    Left = 848
    Top = 65528
    object Files1: TMenuItem
      Caption = '&Files'
      object LoadData1: TMenuItem
        Caption = '&Load Data'
        OnClick = LoadData1Click
      end
      object LoadRates1: TMenuItem
        Caption = 'Load &Rates'
        OnClick = LoadRates1Click
      end
      object LoadGeometrries1: TMenuItem
        Caption = 'Load &Geometries'
        OnClick = LoadGeometrries1Click
      end
      object N11: TMenuItem
        Caption = '-'
      end
      object LoadTestData: TMenuItem
        Caption = 'Load &Test-Data'
        Enabled = False
        OnClick = LoadTestDataClick
      end
      object WhichFile1: TMenuItem
        Caption = '&Which File?'
        OnClick = WhichFile1Click
      end
      object N15: TMenuItem
        Caption = '-'
      end
      object GenerateGrid1: TMenuItem
        Caption = 'Generate &Grid'
        OnClick = GenerateGrid1Click
      end
      object N14: TMenuItem
        Caption = '-'
      end
      object SaveResults1: TMenuItem
        Caption = '&Save Results'
        OnClick = SaveResults1Click
      end
      object N1: TMenuItem
        Caption = '-'
      end
      object Exit1: TMenuItem
        Caption = '&Exit'
        OnClick = Exit1Click
      end
    end
    object Statistics1: TMenuItem
      Caption = '&Statistics'
      object Grenzeanwenden1: TMenuItem
        AutoCheck = True
        Caption = '&Use Boundary'
      end
      object N2: TMenuItem
        Caption = '-'
      end
      object Verteilungsdicht1: TMenuItem
        AutoCheck = True
        Caption = 'Use &PDF'
        Enabled = False
      end
      object KeepMinMax1: TMenuItem
        Caption = '-'
      end
      object KeepMinMaxValues1: TMenuItem
        AutoCheck = True
        Caption = '&Keep Min/Max-Values'
        Checked = True
      end
      object Mittelwertangeben1: TMenuItem
        AutoCheck = True
        Caption = 'Show &Mean-Value'
        OnClick = Mittelwertangeben1Click
      end
      object N4: TMenuItem
        Caption = '-'
      end
      object CorrelationAnalysis1: TMenuItem
        Caption = '&Correlation Analysis'
        Enabled = False
        OnClick = CorrelationAnalysis1Click
      end
      object N5: TMenuItem
        Caption = '-'
      end
      object CutCorrelation1: TMenuItem
        AutoCheck = True
        Caption = '&Cut Correlation'
      end
      object CorrelationAnalysis2: TMenuItem
        AutoCheck = True
        Caption = 'Correlation &Analysis'
      end
      object ParetoAnalysis1: TMenuItem
        AutoCheck = True
        Caption = '&Pareto Analysis'
      end
      object nDimInterpolation1: TMenuItem
        AutoCheck = True
        Caption = '&n-Dim Interpolation'
        Checked = True
      end
      object N9: TMenuItem
        Caption = '-'
      end
      object PlotAdditionalInformation: TMenuItem
        AutoCheck = True
        Caption = 'Plot Additional &Information'
        OnClick = PlotAdditionalInformationClick
      end
      object ShowValues1: TMenuItem
        AutoCheck = True
        Caption = 'Show Input &Data'
        OnClick = ExperienceParaGroupBoxClick
      end
      object ShowRecalcData1: TMenuItem
        AutoCheck = True
        Caption = 'Show Recalculated &Data'
        OnClick = ExperienceParaGroupBoxClick
      end
      object ShowFocus1: TMenuItem
        AutoCheck = True
        Caption = 'Show &Focus'
        OnClick = ExperienceParaGroupBoxClick
      end
    end
    object Solver1: TMenuItem
      Caption = 'Sol&ver'
      object ShowError1: TMenuItem
        AutoCheck = True
        Caption = 'Show &Error'
        OnClick = ShowError1Click
      end
      object LeaveOneOutSingle: TMenuItem
        Caption = '&Leave-One-Out Single Point'
        OnClick = LeaveOneOutSingleClick
      end
      object LeaveOneOutAll: TMenuItem
        Caption = 'Leave-One-Out &All Points'
        OnClick = LeaveOneOutAllClick
      end
      object CheckNumberOfSupportingPoints: TMenuItem
        Caption = '&Check Number of Sup.Points'
        OnClick = CheckNumberOfSupportingPointsClick
      end
      object N7: TMenuItem
        Caption = '-'
      end
      object InputEqualizer1: TMenuItem
        Caption = '&Input Equalizer'
        Enabled = False
        OnClick = InputEqualizer1Click
      end
      object SolverSettings1: TMenuItem
        Caption = 'Solver &Settings'
        OnClick = SolverSettings1Click
      end
      object N13: TMenuItem
        Caption = '-'
      end
      object ShowReferenceCurve1Para: TMenuItem
        Caption = '&Show Measurement Curve (1 Para.)'
        OnClick = ShowReferenceCurve1ParaClick
      end
      object CalculateReference1Para1: TMenuItem
        AutoCheck = True
        Caption = 'Calculate &Reference Curve (1 Para.)'
      end
      object ClearReference1Para1: TMenuItem
        Caption = 'C&lear Reference Curve (1 Para.)'
        OnClick = ClearReference1Para1Click
      end
    end
    object Results1: TMenuItem
      Caption = '&Results-2D'
      object Fire: TMenuItem
        AutoCheck = True
        Caption = 'Fire'
        Checked = True
        RadioItem = True
      end
      object Ice: TMenuItem
        AutoCheck = True
        Caption = 'Ice'
        RadioItem = True
      end
      object Grass: TMenuItem
        AutoCheck = True
        Caption = 'Grass'
        RadioItem = True
      end
      object N3: TMenuItem
        Caption = '-'
      end
      object CopytoClipboard1: TMenuItem
        Caption = '&Copy to Clipboard'
        OnClick = CopytoClipboard1Click
      end
      object N8: TMenuItem
        Caption = '-'
      end
      object Bars1: TMenuItem
        AutoCheck = True
        Caption = 'Bars &1'
      end
      object Bars2: TMenuItem
        AutoCheck = True
        Caption = 'Bars &2'
      end
    end
    object Results2: TMenuItem
      Caption = 'Results-3D'
      object autumn1: TMenuItem
        AutoCheck = True
        Caption = 'Autumn'
        RadioItem = True
      end
      object blue1: TMenuItem
        AutoCheck = True
        Caption = 'Blue'
        RadioItem = True
      end
      object summer1: TMenuItem
        AutoCheck = True
        Caption = 'Summer'
        RadioItem = True
      end
      object pink1: TMenuItem
        AutoCheck = True
        Caption = 'Pink'
        RadioItem = True
      end
      object bone1: TMenuItem
        AutoCheck = True
        Caption = 'Bone'
        RadioItem = True
      end
      object cool1: TMenuItem
        AutoCheck = True
        Caption = 'Cool'
        RadioItem = True
      end
      object copper1: TMenuItem
        AutoCheck = True
        Caption = 'Copper'
        RadioItem = True
      end
      object gray1: TMenuItem
        AutoCheck = True
        Caption = 'Gray'
        RadioItem = True
      end
      object green1: TMenuItem
        AutoCheck = True
        Caption = 'Green'
        RadioItem = True
      end
      object jet1: TMenuItem
        AutoCheck = True
        Caption = 'Jet'
        Checked = True
        RadioItem = True
      end
      object hot1: TMenuItem
        AutoCheck = True
        Caption = 'Hot'
        RadioItem = True
      end
      object red1: TMenuItem
        AutoCheck = True
        Caption = 'Red'
        RadioItem = True
      end
      object spring1: TMenuItem
        AutoCheck = True
        Caption = 'Spring'
        RadioItem = True
      end
      object winter1: TMenuItem
        AutoCheck = True
        Caption = 'Winter'
        RadioItem = True
      end
      object rainbow1: TMenuItem
        AutoCheck = True
        Caption = 'Rainbow'
        RadioItem = True
      end
      object N6: TMenuItem
        Caption = '-'
      end
      object CopytoFile1: TMenuItem
        Caption = '&Copy to File'
        OnClick = Copy4Click
      end
      object N10: TMenuItem
        Caption = '-'
      end
      object ChangePositionofLegend1: TMenuItem
        AutoCheck = True
        Caption = 'Change &Position of Legend'
        OnClick = ChangePositionofLegend1Click
      end
    end
    object Help1: TMenuItem
      Caption = '&Help'
      object HelpContext1: TMenuItem
        Caption = 'Help Context'
        Enabled = False
        OnClick = HelpContext1Click
      end
      object N12: TMenuItem
        Caption = '-'
      end
      object About1: TMenuItem
        Caption = '&About'
        OnClick = About1Click
      end
      object Test1: TMenuItem
        Caption = 'Test'
        Enabled = False
        Visible = False
        OnClick = Test1Click
      end
      object Test2: TMenuItem
        Caption = 'Test2'
        Enabled = False
        Visible = False
      end
    end
  end
  object SaveDialog1: TSaveDialog
    Left = 912
    Top = 65528
  end
end
