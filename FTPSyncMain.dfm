object FTPSyncForm: TFTPSyncForm
  Left = 0
  Top = 0
  Caption = 'FTP File Sync Pro'
  ClientHeight = 600
  ClientWidth = 800
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  Menu = MainMenu1
  Position = poScreenCenter
  PixelsPerInch = 96
  TextHeight = 13
  object pnlMain: TPanel
    Left = 0
    Top = 0
    Width = 800
    Height = 600
    Align = alClient
    BevelOuter = bvNone
    TabOrder = 0
    object gbFTPConnection: TGroupBox
      Left = 16
      Top = 16
      Width = 768
      Height = 120
      Caption = ' FTP Connection Settings '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 0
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
        Left = 450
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
        TabOrder = 0
        Text = 'localhost'
      end
      object edtUsername: TEdit
        Left = 314
        Top = 21
        Width = 120
        Height = 21
        TabOrder = 1
        Text = 'test'
      end
      object edtPassword: TEdit
        Left = 514
        Top = 21
        Width = 120
        Height = 21
        PasswordChar = '*'
        TabOrder = 2
      end      object edtFTPPath: TEdit
        Left = 86
        Top = 61
        Width = 150
        Height = 21
        TabOrder = 3
        Text = '/'
      end      object chkUseSFTP: TCheckBox
        Left = 370
        Top = 62
        Width = 80
        Height = 17
        Caption = 'Use SFTP'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 4
        OnClick = chkUseSFTPClick
      end
      object btnTestFTP: TButton
        Left = 250
        Top = 59
        Width = 100
        Height = 25
        Caption = 'Test Connection'
        TabOrder = 5
        OnClick = btnTestFTPClick
      end
    end
    object gbFileSync: TGroupBox
      Left = 16
      Top = 150
      Width = 768
      Height = 120
      Caption = ' File Synchronization Settings '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 1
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
        Width = 96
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
        Left = 86
        Top = 21
        Width = 400
        Height = 21
        TabOrder = 0
      end      object btnBrowse: TButton
        Left = 500
        Top = 19
        Width = 75
        Height = 25
        Caption = 'Browse...'
        TabOrder = 1
        OnClick = btnBrowseClick
      end
      object edtInterval: TEdit
        Left = 120
        Top = 61
        Width = 60
        Height = 21
        TabOrder = 2
        Text = '10'
      end      object btnStartSync: TButton
        Left = 200
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Start Sync'
        TabOrder = 3
        OnClick = btnStartSyncClick
      end      object btnStopSync: TButton
        Left = 290
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Stop Sync'
        Enabled = False
        TabOrder = 4
        OnClick = btnStopSyncClick
      end      object btnSaveConfig: TButton
        Left = 400
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Save Config'
        TabOrder = 5
        OnClick = btnSaveConfigClick
      end      object btnLoadConfig: TButton
        Left = 490
        Top = 59
        Width = 80
        Height = 25
        Caption = 'Load Config'
        TabOrder = 6
        OnClick = btnLoadConfigClick
      end
    end
    object gbSyncStatus: TGroupBox
      Left = 16
      Top = 285
      Width = 768
      Height = 60
      Caption = ' Sync Status '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 2
      object lblProgress: TLabel
        Left = 16
        Top = 24
        Width = 47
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
        Left = 80
        Top = 21
        Width = 400
        Height = 17
        TabOrder = 0
      end      object btnClearLog: TButton
        Left = 500
        Top = 19
        Width = 75
        Height = 25
        Caption = 'Clear Log'
        TabOrder = 1
        OnClick = btnClearLogClick
      end
    end
    object gbActivityLog: TGroupBox
      Left = 16
      Top = 360
      Width = 768
      Height = 200
      Caption = ' Activity Log '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 3
      object memoLog: TMemo
        Left = 16
        Top = 20
        Width = 736
        Height = 165
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Courier New'
        Font.Style = []
        ParentFont = False
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 581
    Width = 800
    Height = 19
    Panels = <
      item
        Text = 'Ready'
        Width = 300
      end
      item
        Width = 50
      end>
  end
  object dlgOpen: TOpenDialog
    Left = 720
    Top = 16
  end
  object dlgSave: TSaveDialog
    DefaultExt = 'cfg'
    Filter = 'Config Files (*.cfg)|*.cfg|All Files (*.*)|*.*'
    Left = 720
    Top = 48
  end
  object MainMenu1: TMainMenu
    Left = 720
    Top = 80    object miFile: TMenuItem
      Caption = '&File'
      object miNewSession: TMenuItem
        Caption = '&New Session'
        ShortCut = 16462
        OnClick = miNewSessionClick
      end
      object miOpenSession: TMenuItem
        Caption = '&Open Session...'
        ShortCut = 16463
        OnClick = miOpenSessionClick
      end
      object N1: TMenuItem
        Caption = '-'
      end
      object miSaveSessionAs: TMenuItem
        Caption = 'Save Session &As...'
        ShortCut = 16449
        OnClick = miSaveSessionAsClick
      end
      object N2: TMenuItem
        Caption = '-'
      end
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
      Caption = '&Help'      object miAbout: TMenuItem
        Caption = '&About...'
        OnClick = miAboutClick
      end
    end
  end
end
