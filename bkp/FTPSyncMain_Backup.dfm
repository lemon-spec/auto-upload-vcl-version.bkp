object FTPSyncForm: TFTPSyncForm
  Left = 0
  Top = 0
  Caption = 'FTP File Sync Pro'
  ClientHeight = 700
  ClientWidth = 950
  Color = clBtnFace
  Constraints.MinHeight = 600
  Constraints.MinWidth = 800
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  Menu = MainMenu1
  Position = poScreenCenter
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  TextHeight = 13
  object pnlMain: TPanel
    Left = 0
    Top = 0
    Width = 950
    Height = 681
    Align = alClient
    BevelOuter = bvNone
    TabOrder = 0
    ExplicitWidth = 946
    ExplicitHeight = 680
    DesignSize = (
      950
      681)
    object gbFTPConnection: TGroupBox
      Left = 16
      Top = 16
      Width = 918
      Height = 120
      Anchors = [akLeft, akTop, akRight]
      Caption = ' FTP Connection Settings '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 0
      ExplicitWidth = 914
      object lblFTPServer: TLabel
        Left = 16
        Top = 24
        Width = 57
        Height = 13
        Caption = 'FTP Server:'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object lblUsername: TLabel
        Left = 250
        Top = 24
        Width = 52
        Height = 13
        Caption = 'Username:'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object lblPassword: TLabel
        Left = 500
        Top = 24
        Width = 50
        Height = 13
        Caption = 'Password:'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object lblFTPPath: TLabel
        Left = 16
        Top = 64
        Width = 47
        Height = 13
        Caption = 'FTP Path:'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object edtFTPServer: TEdit
        Left = 86
        Top = 21
        Width = 150
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        Text = 'localhost'
      end
      object edtUsername: TEdit
        Left = 314
        Top = 21
        Width = 150
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 1
        Text = 'test'
      end
      object edtPassword: TEdit
        Left = 564
        Top = 21
        Width = 150
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        PasswordChar = '*'
        TabOrder = 2
      end
      object edtFTPPath: TEdit
        Left = 86
        Top = 61
        Width = 150
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 3
        Text = '/'
      end
      object btnTestFTP: TButton
        Left = 250
        Top = 59
        Width = 100
        Height = 25
        Caption = 'Test Connection'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 4
        OnClick = btnTestFTPClick
      end
    end
    object gbFileSync: TGroupBox
      Left = 16
      Top = 150
      Width = 918
      Height = 120
      Anchors = [akLeft, akTop, akRight]
      Caption = ' File Synchronization Settings '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 1
      ExplicitWidth = 914
      DesignSize = (
        918
        120)
      object lblSourcePath: TLabel
        Left = 16
        Top = 24
        Width = 62
        Height = 13
        Caption = 'Source Path:'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object lblInterval: TLabel
        Left = 16
        Top = 64
        Width = 92
        Height = 13
        Caption = 'Interval (seconds):'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object edtSourcePath: TEdit
        Left = 94
        Top = 21
        Width = 400
        Height = 21
        Anchors = [akLeft, akTop, akRight]
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        ReadOnly = True
        TabOrder = 0
        ExplicitWidth = 396
      end
      object btnBrowse: TButton
        Left = 504
        Top = 19
        Width = 75
        Height = 25
        Anchors = [akTop, akRight]
        Caption = 'Browse...'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 1
        OnClick = btnBrowseClick
        ExplicitLeft = 500
      end
      object edtInterval: TEdit
        Left = 106
        Top = 61
        Width = 60
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 2
        Text = '10'
      end
      object btnStartSync: TButton
        Left = 200
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Start Sync'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 3
        OnClick = btnStartSyncClick
      end
      object btnStopSync: TButton
        Left = 290
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Stop Sync'
        Enabled = False
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 4
        OnClick = btnStopSyncClick
      end
      object btnSaveConfig: TButton
        Left = 390
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Save Config'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 5
        OnClick = btnSaveConfigClick
      end
      object btnLoadConfig: TButton
        Left = 480
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Load Config'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 6
        OnClick = btnLoadConfigClick
      end
    end
    object gbSyncStatus: TGroupBox
      Left = 16
      Top = 284
      Width = 918
      Height = 80
      Anchors = [akLeft, akTop, akRight]
      Caption = ' Sync Status '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 2
      ExplicitWidth = 914
      object lblProgress: TLabel
        Left = 16
        Top = 24
        Width = 46
        Height = 13
        Caption = 'Progress:'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object pbProgress: TProgressBar
        Left = 76
        Top = 21
        Width = 400
        Height = 20
        TabOrder = 0
      end
      object btnClearLog: TButton
        Left = 490
        Top = 19
        Width = 80
        Height = 25
        Caption = 'Clear Log'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 1
        OnClick = btnClearLogClick
      end
    end
    object gbActivityLog: TGroupBox
      Left = 16
      Top = 378
      Width = 918
      Height = 285
      Anchors = [akLeft, akTop, akRight, akBottom]
      Caption = ' Activity Log '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 3
      ExplicitWidth = 914
      ExplicitHeight = 284
      DesignSize = (
        918
        285)
      object memoLog: TMemo
        Left = 16
        Top = 24
        Width = 886
        Height = 245
        Anchors = [akLeft, akTop, akRight, akBottom]
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Consolas'
        Font.Style = []
        ParentFont = False
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
        ExplicitWidth = 882
        ExplicitHeight = 244
      end
    end
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 681
    Width = 950
    Height = 19
    Panels = <
      item
        Text = 'Ready'
        Width = 300
      end
      item
        Width = 50
      end>
    ExplicitTop = 680
    ExplicitWidth = 946
  end
  object dlgOpen: TOpenDialog
    Left = 800
    Top = 16
  end
  object dlgSave: TSaveDialog
    DefaultExt = 'cfg'
    Filter = 'Config Files (*.cfg)|*.cfg|All Files (*.*)|*.*'
    Left = 832
    Top = 16
  end
  object MainMenu1: TMainMenu
    Left = 864
    Top = 16
    object miFile: TMenuItem
      Caption = '&File'
      object miSaveConfig: TMenuItem
        Caption = '&Save Configuration...'
        ShortCut = 16467
        OnClick = btnSaveConfigClick
      end
      object miLoadConfig: TMenuItem
        Caption = '&Load Configuration...'
        ShortCut = 16463
        OnClick = btnLoadConfigClick
      end
      object miExit: TMenuItem
        Caption = 'E&xit'
        ShortCut = 32883
        OnClick = miExitClick
      end
    end
    object miHelp: TMenuItem
      Caption = '&Help'
      object miAbout: TMenuItem
        Caption = '&About...'
        OnClick = miAboutClick
      end
    end
  end
end
