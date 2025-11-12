//---------------------------------------------------------------------------
#ifndef FTPSyncMainH
#define FTPSyncMainH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <ComCtrls.hpp>
#include <Dialogs.hpp>
#include <Menus.hpp>
#include <Windows.h>
// Removed C++11 headers that aren't available in older C++Builder
//---------------------------------------------------------------------------

// Forward declaration
class TFTPSyncForm;

// Helper class for thread synchronization
class TLogUpdateNotify : public TObject
{
private:
	TFTPSyncForm* Form;
	String LogEntry;
public:
	TLogUpdateNotify(TFTPSyncForm* form, const String& entry) : Form(form), LogEntry(entry) {}
	void Execute();
};

// Worker thread function
DWORD WINAPI SyncWorkerThreadProc(LPVOID lpParam);
//---------------------------------------------------------------------------

class TFTPSyncForm : public TForm
{
__published:	// IDE-managed Components
	// Main panel
	TPanel *pnlMain;
		// FTP Connection Settings
	TGroupBox *gbFTPConnection;
	TLabel *lblFTPServer;
	TEdit *edtFTPServer;
	TLabel *lblUsername;
	TEdit *edtUsername;
	TLabel *lblPassword;
	TEdit *edtPassword;
	TLabel *lblFTPPath;
	TEdit *edtFTPPath;
	TCheckBox *chkUseSFTP;  // New: SFTP checkbox
	TButton *btnTestFTP;
	
	// File Sync Settings
	TGroupBox *gbFileSync;
	TLabel *lblSourcePath;
	TEdit *edtSourcePath;
	TButton *btnBrowse;
	TLabel *lblInterval;
	TEdit *edtInterval;
	TButton *btnStartSync;
	TButton *btnStopSync;
	TButton *btnSaveConfig;
	TButton *btnLoadConfig;
	
	// Sync Status
	TGroupBox *gbSyncStatus;
	TLabel *lblProgress;
	TProgressBar *pbProgress;
	TButton *btnClearLog;
	
	// Activity Log
	TGroupBox *gbActivityLog;
	TMemo *memoLog;
	
	// Dialogs
	TOpenDialog *dlgOpen;
	TSaveDialog *dlgSave;	// Menu
	TMainMenu *MainMenu1;
	TMenuItem *miFile;
	TMenuItem *miNewSession;
	TMenuItem *miOpenSession;
	TMenuItem *miSaveSessionAs;
	TMenuItem *miSaveConfig;
	TMenuItem *miLoadConfig;
	TMenuItem *miExit;
	TMenuItem *miHelp;
	TMenuItem *miAbout;
		// Status bar
	TStatusBar *StatusBar1;

	// Event handlers (must be in __published section)
	void __fastcall btnBrowseClick(TObject *Sender);
	void __fastcall btnTestFTPClick(TObject *Sender);
	void __fastcall btnStartSyncClick(TObject *Sender);
	void __fastcall btnStopSyncClick(TObject *Sender);
	void __fastcall btnSaveConfigClick(TObject *Sender);
	void __fastcall btnLoadConfigClick(TObject *Sender);
	void __fastcall btnClearLogClick(TObject *Sender);
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall miNewSessionClick(TObject *Sender);
	void __fastcall miOpenSessionClick(TObject *Sender);
	void __fastcall miSaveSessionAsClick(TObject *Sender);
	void __fastcall miAboutClick(TObject *Sender);
	void __fastcall miExitClick(TObject *Sender);
	void __fastcall chkUseSFTPClick(TObject *Sender); // New: SFTP checkbox event handler

private:	// User declarations
	bool m_isRunning;
	HANDLE m_syncThread;
	CRITICAL_SECTION m_logMutex;
	String m_currentSessionName; // Track current session name
		// Configuration structure
	struct FTPConfig {
		String ftpServer;
		String username;
		String password;
		String ftpPath;
		String sourcePath;
		int interval;
		bool useSFTP;  // New: SFTP flag
	} m_config;

public:		// User declarations
	__fastcall TFTPSyncForm(TComponent* Owner);
	
	// Helper methods
	void LogMessage(const String& message, const String& level = "INFO");
	void UpdateProgress(int percentage);
	void UpdateStatus(const String& status);	bool TestFTPConnection();
	bool TestSFTPConnection();  // New: SFTP connection test
	bool TransferFileToFTP(const String& localFilePath, const String& fileName);
	bool TransferFileToSFTP(const String& localFilePath, const String& fileName);  // New: SFTP transfer
	bool CreateFTPDirectoryPath(HINTERNET hConnect, const String& dirPath);
	bool CreateSFTPDirectoryPath(const String& dirPath);  // New: SFTP directory creation
	void ScanDirectoryRecursive(const String& directory, int& filesFound, int& filesTransferred);
	void StartSync();
	void StopSync();
	void SyncWorkerThread();
	void SaveConfiguration();
	void LoadConfiguration();
	bool CheckAdminPrivileges();
	void RequestAdminPrivileges();
	void CreateNewSession();
	// Session management methods
	void SaveSessionAs(const String& sessionName);
	void LoadSession(const String& sessionName);
	void ShowSessionSelector();
	TStringList* GetAvailableSessions();
	String GetSessionsDirectory();
	void SetFieldsLocked(bool locked);
	
	// File logging methods
	void InitializeFileLogging();
	void WriteToLogFile(const String& message, const String& level);
	String GetLogFileName();
	String GetLogsDirectory();
	void CleanupOldLogs(int daysToKeep = 30);
	String GetTempDir(); // New: GetTempDir method
};
//---------------------------------------------------------------------------
extern PACKAGE TFTPSyncForm *FTPSyncForm;
//---------------------------------------------------------------------------
#endif
