//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "FTPSyncMain.h"
#include <FileCtrl.hpp>
#include <Registry.hpp>
#include <wininet.h>
#include <shellapi.h>
#include <sddl.h>
#include <stdio.h>
#include <string.h>
#include <Dialogs.hpp>
#include <shlobj.h>
#include <objbase.h>

// SFTP support includes
#ifdef USE_LIBSSH2
#include <libssh2.h>
#include <libssh2_sftp.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#endif

// Link required libraries
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "advapi32.lib")
#ifdef USE_LIBSSH2
#pragma comment(lib, "libssh2.lib")
#pragma comment(lib, "ws2_32.lib")
#endif
#pragma comment(lib, "ole32.lib")
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFTPSyncForm *FTPSyncForm;
//---------------------------------------------------------------------------

__fastcall TFTPSyncForm::TFTPSyncForm(TComponent* Owner)
	: TForm(Owner), m_isRunning(false), m_syncThread(NULL)
{
	InitializeCriticalSection(&m_logMutex);
	
	// Initialize default values
	// Note: Form components will be initialized after constructor
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::FormCreate(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
		// Initialize default values first
	if (edtFTPServer) edtFTPServer->Text = "localhost";
	if (edtUsername) edtUsername->Text = "test";
	if (edtPassword) edtPassword->Text = "";
	if (edtFTPPath) edtFTPPath->Text = "/";
	if (edtSourcePath) edtSourcePath->Text = "";
	if (edtInterval) edtInterval->Text = "10";
	if (chkUseSFTP) chkUseSFTP->Checked = false; // Default to FTP
	
	// Set initial button caption
	if (btnTestFTP) btnTestFTP->Caption = "Test FTP Connection";
	
	// Initialize file logging system
	InitializeFileLogging();
	
	// Log startup
	LogMessage("FTP File Sync Pro application started", "INFO");
	UpdateStatus("Ready");
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::FormDestroy(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	
	// Log shutdown
	LogMessage("=== FTP File Sync Pro Shutting Down ===", "INFO");
	WriteToLogFile("Application closed at: " + FormatDateTime("yyyy-mm-dd hh:nn:ss", Now()), "INFO");
	WriteToLogFile("=======================================", "INFO");
	
	StopSync();
	DeleteCriticalSection(&m_logMutex);
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnBrowseClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	
	// Simple folder browser using Windows API
	BROWSEINFOA bi = { 0 };
	bi.hwndOwner = Handle;
	bi.lpszTitle = "Select Source Directory";
	bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
	
	LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);
	if (pidl != NULL) {
		char path[MAX_PATH];
		if (SHGetPathFromIDListA(pidl, path)) {
			edtSourcePath->Text = String(path);
		}
		CoTaskMemFree(pidl);
	}
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnTestFTPClick(TObject *Sender)
{	(void)Sender; // Suppress unused parameter warning
	btnTestFTP->Enabled = false;
	String protocol = chkUseSFTP->Checked ? "SFTP" : "FTP";
	btnTestFTP->Caption = "Testing " + protocol + "...";
	
	try {
		bool result;
		if (chkUseSFTP->Checked) {
			result = TestSFTPConnection();
		} else {
			result = TestFTPConnection();
		}
		
		if (result) {
			LogMessage(protocol + " connection test successful", "SUCCESS");
			ShowMessage(protocol + " connection successful!");
		} else {
			LogMessage(protocol + " connection test failed", "ERROR");
			ShowMessage(protocol + " connection failed! Please check your settings.");
		}
	} catch (const Exception& e) {
		LogMessage(protocol + " test error: " + e.Message, "ERROR");
		ShowMessage("Error testing FTP connection: " + e.Message);
	}
	
	btnTestFTP->Enabled = true;
	btnTestFTP->Caption = "Test Connection";
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnStartSyncClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	if (edtSourcePath->Text.Trim().IsEmpty()) {
		ShowMessage("Please select a source directory first!");
		return;
	}
	
	if (edtFTPServer->Text.Trim().IsEmpty() || 
		edtUsername->Text.Trim().IsEmpty() || 
		edtPassword->Text.Trim().IsEmpty()) {
		ShowMessage("Please fill in all FTP connection details!");
		return;
	}
	
	StartSync();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnStopSyncClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	StopSync();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnSaveConfigClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	SaveConfiguration();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnLoadConfigClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	LoadConfiguration();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::btnClearLogClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	memoLog->Clear();
	LogMessage("Log cleared", "INFO");
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::miAboutClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	ShowMessage("FTP File Sync Pro\n"
				"Version 1.0\n"
				"Developed by Dev\n\n"
				"Professional file synchronization tool for FTP servers.");
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::miExitClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::miNewSessionClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	CreateNewSession();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::miOpenSessionClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	ShowSessionSelector();
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::miSaveSessionAsClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	
	String sessionName = InputBox("Save Session", "Enter session name:", "");
	if (!sessionName.IsEmpty()) {
		SaveSessionAs(sessionName);
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::CreateNewSession()
{
	// Create a new instance of the FTP Sync form
	TFTPSyncForm* newSession = new TFTPSyncForm(Application);
	
	// Set a different caption to distinguish the sessions
	static int sessionCounter = 1;
	sessionCounter++;
	newSession->Caption = "FTP File Sync Pro - Session " + IntToStr(sessionCounter);
	
	// Show the new session window
	newSession->Show();
	
	LogMessage("New session window created", "INFO");
}
//---------------------------------------------------------------------------

String TFTPSyncForm::GetSessionsDirectory()
{
	String appDir = ExtractFilePath(Application->ExeName);
	String sessionsDir = appDir + "Sessions\\";
	
	// Create directory if it doesn't exist
	if (!DirectoryExists(sessionsDir)) {
		ForceDirectories(sessionsDir);
	}
	
	return sessionsDir;
}
//---------------------------------------------------------------------------

void TFTPSyncForm::SaveSessionAs(const String& sessionName)
{
	try {
		String sessionFile = GetSessionsDirectory() + sessionName + ".ftp";
		
		FILE* file = fopen(AnsiString(sessionFile).c_str(), "w");
		if (file == NULL) {
			throw Exception("Failed to create session file");
		}
		
		fprintf(file, "[FTPSyncSession]\n");
		fprintf(file, "SessionName=%s\n", AnsiString(sessionName).c_str());
		fprintf(file, "FTPServer=%s\n", AnsiString(edtFTPServer->Text).c_str());
		fprintf(file, "Username=%s\n", AnsiString(edtUsername->Text).c_str());
		fprintf(file, "Password=%s\n", AnsiString(edtPassword->Text).c_str());		fprintf(file, "FTPPath=%s\n", AnsiString(edtFTPPath->Text).c_str());
		fprintf(file, "SourcePath=%s\n", AnsiString(edtSourcePath->Text).c_str());
		fprintf(file, "Interval=%s\n", AnsiString(edtInterval->Text).c_str());
		fprintf(file, "UseSFTP=%s\n", chkUseSFTP->Checked ? "1" : "0");
		
		fclose(file);
		
		m_currentSessionName = sessionName;
		Caption = "FTP File Sync Pro - " + sessionName;
		
		LogMessage("Session saved as: " + sessionName, "SUCCESS");
		ShowMessage("Session '" + sessionName + "' saved successfully!");
		
	} catch (const Exception& e) {
		LogMessage("Failed to save session: " + e.Message, "ERROR");
		ShowMessage("Error saving session: " + e.Message);
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::LoadSession(const String& sessionName)
{
	try {
		String sessionFile = GetSessionsDirectory() + sessionName + ".ftp";
		
		if (!FileExists(sessionFile)) {
			throw Exception("Session file not found: " + sessionName);
		}
		
		FILE* file = fopen(AnsiString(sessionFile).c_str(), "r");
		if (file == NULL) {
			throw Exception("Failed to open session file");
		}
		
		char line[1024];
		while (fgets(line, sizeof(line), file)) {
			String lineStr = String(line).Trim();
			
			if (lineStr.Pos("FTPServer=") == 1) {
				edtFTPServer->Text = lineStr.SubString(11, lineStr.Length());
			}
			else if (lineStr.Pos("Username=") == 1) {
				edtUsername->Text = lineStr.SubString(10, lineStr.Length());
			}
			else if (lineStr.Pos("Password=") == 1) {
				edtPassword->Text = lineStr.SubString(10, lineStr.Length());
			}
			else if (lineStr.Pos("FTPPath=") == 1) {
				edtFTPPath->Text = lineStr.SubString(9, lineStr.Length());
			}
			else if (lineStr.Pos("SourcePath=") == 1) {
				edtSourcePath->Text = lineStr.SubString(12, lineStr.Length());
			}			else if (lineStr.Pos("Interval=") == 1) {
				edtInterval->Text = lineStr.SubString(10, lineStr.Length());
			}
			else if (lineStr.Pos("UseSFTP=") == 1) {
				String sftpValue = lineStr.SubString(9, lineStr.Length());
				chkUseSFTP->Checked = (sftpValue == "1");
			}
		}
		
		fclose(file);
		
		m_currentSessionName = sessionName;
		Caption = "FTP File Sync Pro - " + sessionName;
		
		LogMessage("Session loaded: " + sessionName, "SUCCESS");
		
	} catch (const Exception& e) {
		LogMessage("Failed to load session: " + e.Message, "ERROR");
		ShowMessage("Error loading session: " + e.Message);
	}
}
//---------------------------------------------------------------------------

TStringList* TFTPSyncForm::GetAvailableSessions()
{
	TStringList* sessions = new TStringList();
	
	try {
		String sessionsDir = GetSessionsDirectory();
		TSearchRec searchRec;
		
		if (FindFirst(sessionsDir + "*.ftp", faAnyFile, searchRec) == 0) {
			do {
				String sessionName = ChangeFileExt(searchRec.Name, "");
				sessions->Add(sessionName);
			} while (FindNext(searchRec) == 0);
			FindClose(searchRec);
		}
		
	} catch (...) {
		// Ignore errors
	}
	
	return sessions;
}
//---------------------------------------------------------------------------

void TFTPSyncForm::ShowSessionSelector()
{
	TStringList* sessions = GetAvailableSessions();
	
	try {
		if (sessions->Count == 0) {
			ShowMessage("No saved sessions found. Use 'Save Session As...' to create a session first.");
			return;
		}
		
		// Create a simple selection dialog
		String sessionList = "";
		for (int i = 0; i < sessions->Count; i++) {
			sessionList += IntToStr(i + 1) + ". " + sessions->Strings[i] + "\n";
		}
		
		String prompt = "Available sessions:\n\n" + sessionList + "\nEnter session number to open:";
		String input = InputBox("Open Session", prompt, "1");
		
		if (!input.IsEmpty()) {
			int sessionIndex = StrToIntDef(input, 1) - 1;
			if (sessionIndex >= 0 && sessionIndex < sessions->Count) {
				String selectedSession = sessions->Strings[sessionIndex];
				
				// Create new session window and load the configuration
				TFTPSyncForm* newSession = new TFTPSyncForm(Application);
				newSession->Show();
				newSession->LoadSession(selectedSession);
			} else {
				ShowMessage("Invalid session number.");
			}
		}
		
	} catch (const Exception& e) {
		ShowMessage("Error opening session: " + e.Message);
	}	
	delete sessions;
}
//---------------------------------------------------------------------------

void TFTPSyncForm::SetFieldsLocked(bool locked)
{	// Set enabled state for input fields
	edtFTPServer->Enabled = !locked;
	edtUsername->Enabled = !locked;
	edtPassword->Enabled = !locked;
	edtFTPPath->Enabled = !locked;
	edtSourcePath->Enabled = !locked;
	chkUseSFTP->Enabled = !locked;  // Lock SFTP checkbox during sync
	
	// Set enabled state for buttons
	btnBrowse->Enabled = !locked;
	btnTestFTP->Enabled = !locked;
	btnSaveConfig->Enabled = !locked;
	btnLoadConfig->Enabled = !locked;
	
	// Visual indication - change background color when locked
	TColor bgColor = locked ? clBtnFace : clWindow;
	edtFTPServer->Color = bgColor;
	edtUsername->Color = bgColor;
	edtPassword->Color = bgColor;
	edtFTPPath->Color = bgColor;
	edtSourcePath->Color = bgColor;
		// Keep interval always editable so user can adjust timing during sync
	edtInterval->Enabled = true;
	edtInterval->Color = clWindow;
}
//---------------------------------------------------------------------------

String TFTPSyncForm::GetLogsDirectory()
{
	String appDir = ExtractFilePath(Application->ExeName);
	String logsDir = appDir + "Logs\\";
	
	// Create directory if it doesn't exist
	if (!DirectoryExists(logsDir)) {
		ForceDirectories(logsDir);
	}
	
	return logsDir;
}
//---------------------------------------------------------------------------

String TFTPSyncForm::GetLogFileName()
{
	// Generate filename based on current date: FTPSync_YYYY-MM-DD.log
	TDateTime now = Now();
	String dateStr = FormatDateTime("yyyy-mm-dd", now);
	String sessionName = m_currentSessionName.IsEmpty() ? String("Default") : m_currentSessionName;
	
	// Replace invalid filename characters in session name
	TReplaceFlags flags;
	flags << rfReplaceAll;
	String safeName = StringReplace(sessionName, " ", "_", flags);
	safeName = StringReplace(safeName, "/", "-", flags);
	safeName = StringReplace(safeName, "\\", "-", flags);
	safeName = StringReplace(safeName, ":", "-", flags);
	
	return GetLogsDirectory() + "FTPSync_" + safeName + "_" + dateStr + ".log";
}
//---------------------------------------------------------------------------

void TFTPSyncForm::InitializeFileLogging()
{
	try {
		// Ensure logs directory exists
		GetLogsDirectory();
		
		// Write startup message to today's log file
		WriteToLogFile("=== FTP File Sync Pro Started ===", "INFO");
		WriteToLogFile("Application Version: 1.0", "INFO");
		String sessionInfo = m_currentSessionName.IsEmpty() ? String("Default") : m_currentSessionName;
		WriteToLogFile("Session: " + sessionInfo, "INFO");
		WriteToLogFile("Started at: " + FormatDateTime("yyyy-mm-dd hh:nn:ss", Now()), "INFO");
		WriteToLogFile("==============================", "INFO");
		
		// Clean up old log files (keep last 30 days)
		CleanupOldLogs(30);
		
	} catch (const Exception& e) {
		// Don't let logging errors crash the app, just show in UI log
		LogMessage("Warning: Could not initialize file logging: " + e.Message, "WARNING");
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::WriteToLogFile(const String& message, const String& level)
{
	try {
		String logFile = GetLogFileName();
		
		// Open file in append mode
		FILE* file = fopen(AnsiString(logFile).c_str(), "a");
		if (file != NULL) {
			// Write timestamp, level, and message
			String timestamp = FormatDateTime("yyyy-mm-dd hh:nn:ss", Now());
			String logEntry = String("[") + timestamp + "] [" + level.UpperCase() + "] " + message + "\n";
			
			fputs(AnsiString(logEntry).c_str(), file);
			fclose(file);
		}
		
	} catch (...) {
		// Ignore file logging errors to prevent crashes
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::CleanupOldLogs(int daysToKeep)
{
	try {
		String logsDir = GetLogsDirectory();
		TSearchRec searchRec;
		TDateTime cutoffDate = Date() - daysToKeep;
		
		if (FindFirst(logsDir + "*.log", faAnyFile, searchRec) == 0) {
			do {
				String fullPath = logsDir + searchRec.Name;
						// Get file date using FindData time (non-deprecated method)
				FILETIME ftCreate, ftAccess, ftWrite;
				HANDLE hFile = CreateFileW(fullPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
				if (hFile != INVALID_HANDLE_VALUE) {
					if (GetFileTime(hFile, &ftCreate, &ftAccess, &ftWrite)) {
						SYSTEMTIME stLocal;
						FileTimeToSystemTime(&ftWrite, &stLocal);
						TDateTime fileDate = SystemTimeToDateTime(stLocal);
						
						// Delete files older than the cutoff date
						if (fileDate < cutoffDate) {
							try {
								DeleteFile(fullPath);
								LogMessage("Deleted old log file: " + searchRec.Name, "INFO");
							} catch (...) {
								// Ignore deletion errors
							}
						}
					}
					CloseHandle(hFile);
				}
				
			} while (FindNext(searchRec) == 0);
			FindClose(searchRec);
		}
		
	} catch (...) {
		// Ignore cleanup errors
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::LogMessage(const String& message, const String& level)
{
	EnterCriticalSection(&m_logMutex);
	
	TDateTime now = Now();
	String timestamp = FormatDateTime("yyyy-mm-dd hh:nn:ss", now);
	String logEntry = String("[") + timestamp + "] [" + level + "] " + message;
	
	// Add to memo directly (assuming we're in main thread for now)
	memoLog->Lines->Add(logEntry);
	// Auto-scroll to bottom
	SendMessage(memoLog->Handle, WM_VSCROLL, SB_BOTTOM, 0);
		// Write to daily rotated log file
	WriteToLogFile(message, level);
	
	LeaveCriticalSection(&m_logMutex);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

// Worker thread function implementation
DWORD WINAPI SyncWorkerThreadProc(LPVOID lpParam)
{
	TFTPSyncForm* form = static_cast<TFTPSyncForm*>(lpParam);
	form->SyncWorkerThread();
	return 0;
}
//---------------------------------------------------------------------------

void TFTPSyncForm::UpdateProgress(int percentage)
{
	// Update progress in main thread
	pbProgress->Position = percentage;
}
//---------------------------------------------------------------------------

void TFTPSyncForm::UpdateStatus(const String& status)
{
	if (StatusBar1 && StatusBar1->Panels->Count > 0) {
		StatusBar1->Panels->Items[0]->Text = status;
	}
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::TestFTPConnection()
{
	HINTERNET hInternet = NULL;
	HINTERNET hConnect = NULL;
	bool success = false;
	
	try {
		// Initialize WinINet
		hInternet = InternetOpenW(L"FTPSync/1.0", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
		if (!hInternet) {
			throw Exception("Failed to initialize internet connection");
		}
		
		// Connect to FTP server
		AnsiString serverA = edtFTPServer->Text;
		AnsiString usernameA = edtUsername->Text;
		AnsiString passwordA = edtPassword->Text;
		
		hConnect = InternetConnectA(hInternet, 
			serverA.c_str(), INTERNET_DEFAULT_FTP_PORT,
			usernameA.c_str(), passwordA.c_str(),
			INTERNET_SERVICE_FTP, INTERNET_FLAG_PASSIVE, 0);
		
		if (!hConnect) {
			throw Exception("Failed to connect to FTP server");
		}
		
		success = true;
		
	} catch (const Exception& e) {
		throw;
	}
	
	// Cleanup
	if (hConnect) InternetCloseHandle(hConnect);
	if (hInternet) InternetCloseHandle(hInternet);
	
	return success;
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::TestSFTPConnection()
{
#ifdef USE_LIBSSH2
	// Implementation using libssh2 for SFTP
	// This would require libssh2 to be installed and linked
	LIBSSH2_SESSION *session = NULL;
	LIBSSH2_SFTP *sftp_session = NULL;
	int sock = -1;
	bool success = false;
	
	try {
		// Initialize libssh2
		int rc = libssh2_init(0);
		if (rc != 0) {
			throw Exception("Failed to initialize libssh2");
		}
		
		// Create socket and connect
		struct sockaddr_in sin;
		sock = socket(AF_INET, SOCK_STREAM, 0);
		sin.sin_family = AF_INET;
		sin.sin_port = htons(22); // Default SFTP port
		sin.sin_addr.s_addr = inet_addr(AnsiString(edtFTPServer->Text).c_str());
		
		if (connect(sock, (struct sockaddr*)(&sin), sizeof(struct sockaddr_in)) != 0) {
			throw Exception("Failed to connect to SFTP server");
		}
		
		// Create SSH session
		session = libssh2_session_init();
		if (!session) {
			throw Exception("Failed to initialize SSH session");
		}
		
		// Start up SSH session
		rc = libssh2_session_handshake(session, sock);
		if (rc) {
			throw Exception("SSH handshake failed");
		}
		
		// Authenticate
		rc = libssh2_userauth_password(session, 
			AnsiString(edtUsername->Text).c_str(),
			AnsiString(edtPassword->Text).c_str());
		if (rc) {
			throw Exception("SFTP authentication failed");
		}
		
		// Initialize SFTP session
		sftp_session = libssh2_sftp_init(session);
		if (!sftp_session) {
			throw Exception("Failed to initialize SFTP session");
		}
		
		success = true;
		
	} catch (const Exception& e) {
		throw;
	}
	
	// Cleanup
	if (sftp_session) libssh2_sftp_shutdown(sftp_session);
	if (session) {
		libssh2_session_disconnect(session, "Normal Shutdown");
		libssh2_session_free(session);
	}
	if (sock != -1) closesocket(sock);
	libssh2_exit();
	
	return success;
#else
	// Fallback implementation using WinSCP automation or system commands
	try {
		// For now, we'll use a simple approach with plink (PuTTY's command line tool)
		// In production, you might want to use WinSCP COM interface or libssh2
		
		String server = edtFTPServer->Text;
		String username = edtUsername->Text;
		String password = edtPassword->Text;
		
		// Create a temporary batch file to test SFTP connection
		String tempFile = GetTempDir() + "sftp_test.bat";
		FILE* file = fopen(AnsiString(tempFile).c_str(), "w");
		if (file) {
			fprintf(file, "@echo off\n");
			fprintf(file, "echo quit | plink -sftp -batch -pw \"%s\" %s@%s\n", 
				AnsiString(password).c_str(),
				AnsiString(username).c_str(), 
				AnsiString(server).c_str());
			fclose(file);
		}
		
		// Execute the test (this is a simplified approach)
		STARTUPINFOA si;
		PROCESS_INFORMATION pi;
		ZeroMemory(&si, sizeof(si));
		si.cb = sizeof(si);
		si.dwFlags = STARTF_USESHOWWINDOW;
		si.wShowWindow = SW_HIDE;
		ZeroMemory(&pi, sizeof(pi));
		
		if (CreateProcessA(NULL, AnsiString(tempFile).c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
			WaitForSingleObject(pi.hProcess, 10000); // 10 second timeout
			DWORD exitCode;
			GetExitCodeProcess(pi.hProcess, &exitCode);
			CloseHandle(pi.hProcess);
			CloseHandle(pi.hThread);
			
			// Clean up temp file
			DeleteFileA(AnsiString(tempFile).c_str());
			
			return (exitCode == 0);
		}
		
		// Clean up temp file on failure
		DeleteFileA(AnsiString(tempFile).c_str());
		throw Exception("Failed to execute SFTP test");
		
	} catch (const Exception& e) {
		throw Exception("SFTP test failed: " + e.Message + 
			"\nNote: SFTP support requires PuTTY tools (plink) to be installed and in PATH");
	}
#endif
}
//---------------------------------------------------------------------------

void TFTPSyncForm::StartSync()
{
	m_isRunning = true;
	
	// Update UI - disable buttons
	btnStartSync->Enabled = false;
	btnStopSync->Enabled = true;
	
	// Lock critical FTP and path settings during sync
	SetFieldsLocked(true);
	
	LogMessage("Starting sync process...", "INFO");
	LogMessage("*** Settings locked during sync for safety ***", "INFO");
	UpdateStatus("Sync running");
	
	// Start worker thread using WinAPI
	DWORD threadId;
	m_syncThread = CreateThread(NULL, 0, SyncWorkerThreadProc, this, 0, &threadId);
}
//---------------------------------------------------------------------------

void TFTPSyncForm::StopSync()
{
	if (m_isRunning) {
		m_isRunning = false;
		LogMessage("Stopping sync process...", "INFO");
		UpdateStatus("Stopping...");
		
		// Wait for thread to finish with timeout
		if (m_syncThread != NULL) {
			// Wait up to 5 seconds for graceful shutdown
			DWORD waitResult = WaitForSingleObject(m_syncThread, 5000);
			
			if (waitResult == WAIT_TIMEOUT) {
				// Thread didn't stop gracefully, force terminate
				LogMessage("Force terminating sync thread", "WARNING");
				TerminateThread(m_syncThread, 0);
			}
			
			CloseHandle(m_syncThread);
			m_syncThread = NULL;
		}
		// Update UI - re-enable buttons and settings
		btnStartSync->Enabled = true;
		btnStopSync->Enabled = false;
		
		// Unlock all FTP and path settings
		SetFieldsLocked(false);
		
		LogMessage("Sync process stopped", "INFO");
		LogMessage("*** Settings unlocked - safe to modify ***", "INFO");
		UpdateStatus("Ready");
		UpdateProgress(0);
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::SyncWorkerThread()
{
	int interval = StrToIntDef(edtInterval->Text, 10);
	String sourcePath = edtSourcePath->Text;
	
	while (m_isRunning) {
		try {
			LogMessage("Scanning for files recursively in: " + sourcePath, "INFO");
			UpdateProgress(10);
			
			if (!m_isRunning) break;
			
			// Recursively scan for all files
			int filesFound = 0;
			int filesTransferred = 0;
			
			ScanDirectoryRecursive(sourcePath, filesFound, filesTransferred);
			
			UpdateProgress(100);
			
			if (filesFound > 0) {
				LogMessage(String("Sync cycle completed - Found: ") + IntToStr(filesFound) + 
						  ", Transferred: " + IntToStr(filesTransferred), "SUCCESS");
			} else {
				LogMessage("Sync cycle completed - No files found", "INFO");
			}
					// Wait for next interval (check every 100ms for stop signal)
			int totalWaitMs = interval * 1000;
			int waitedMs = 0;
			while (waitedMs < totalWaitMs && m_isRunning) {
				Sleep(100); // Sleep in small chunks
				waitedMs += 100;
			}
			
			UpdateProgress(0);
			
		} catch (const Exception& e) {
			LogMessage("Error during sync: " + e.Message, "ERROR");
			Sleep(5000); // Wait before retry
		}
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::SaveConfiguration()
{
	try {
		FILE* file = fopen("FTPSync.cfg", "w");
		if (file == NULL) {
			throw Exception("Failed to save configuration file");
		}
		
		fprintf(file, "FTPServer=%s\n", AnsiString(edtFTPServer->Text).c_str());
		fprintf(file, "Username=%s\n", AnsiString(edtUsername->Text).c_str());
		fprintf(file, "Password=%s\n", AnsiString(edtPassword->Text).c_str());
		fprintf(file, "FTPPath=%s\n", AnsiString(edtFTPPath->Text).c_str());		fprintf(file, "SourcePath=%s\n", AnsiString(edtSourcePath->Text).c_str());
		fprintf(file, "Interval=%s\n", AnsiString(edtInterval->Text).c_str());
		fprintf(file, "UseSFTP=%s\n", chkUseSFTP->Checked ? "1" : "0");
		
		fclose(file);
		LogMessage("Configuration saved successfully", "SUCCESS");
		
	} catch (const Exception& e) {
		LogMessage("Failed to save configuration: " + e.Message, "ERROR");
		ShowMessage("Error saving configuration: " + e.Message);
	}
}
//---------------------------------------------------------------------------

void TFTPSyncForm::LoadConfiguration()
{
	try {
		FILE* file = fopen("FTPSync.cfg", "r");
		if (file == NULL) {
			return; // No config file exists yet
		}
		
		char line[512];
		while (fgets(line, sizeof(line), file)) {
			// Remove newline
			char* newline = strchr(line, '\n');
			if (newline) *newline = '\0';
			
			char* pos = strchr(line, '=');
			if (pos != NULL) {
				*pos = '\0'; // Split at =
				char* key = line;
				char* value = pos + 1;
				
				if (strcmp(key, "FTPServer") == 0) {
					edtFTPServer->Text = String(value);
				} else if (strcmp(key, "Username") == 0) {
					edtUsername->Text = String(value);
				} else if (strcmp(key, "Password") == 0) {
					edtPassword->Text = String(value);
				} else if (strcmp(key, "FTPPath") == 0) {
					edtFTPPath->Text = String(value);				} else if (strcmp(key, "SourcePath") == 0) {
					edtSourcePath->Text = String(value);
				} else if (strcmp(key, "Interval") == 0) {
					edtInterval->Text = String(value);
				} else if (strcmp(key, "UseSFTP") == 0) {
					chkUseSFTP->Checked = (strcmp(value, "1") == 0);
				}
			}
		}
		
		fclose(file);
		LogMessage("Configuration loaded successfully", "SUCCESS");
		
	} catch (const Exception& e) {
		LogMessage("Failed to load configuration: " + e.Message, "ERROR");
	}
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::CheckAdminPrivileges()
{
	BOOL isAdmin = FALSE;
	PSID adminGroup = NULL;
	SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
	
	if (AllocateAndInitializeSid(&NtAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
								DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
		CheckTokenMembership(NULL, adminGroup, &isAdmin);
		FreeSid(adminGroup);
	}
	
	return isAdmin == TRUE;
}
//---------------------------------------------------------------------------

void TFTPSyncForm::RequestAdminPrivileges()
{
	wchar_t exePath[MAX_PATH];
	GetModuleFileNameW(NULL, exePath, MAX_PATH);
	
	ShellExecuteW(NULL, L"runas", exePath, NULL, NULL, SW_SHOWNORMAL);
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::TransferFileToFTP(const String& localFilePath, const String& fileName)
{
	// Check if we should stop before starting transfer
	if (!m_isRunning) return false;
	
	HINTERNET hInternet = NULL;
	HINTERNET hConnect = NULL;
	bool success = false;
	
	try {
		// Initialize WinINet
		hInternet = InternetOpenW(L"FTPSync/1.0", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
		if (!hInternet) {
			return false;
		}
		
		// Connect to FTP server
		AnsiString serverA = edtFTPServer->Text;
		AnsiString usernameA = edtUsername->Text;
		AnsiString passwordA = edtPassword->Text;
		
		hConnect = InternetConnectA(hInternet, 
			serverA.c_str(), INTERNET_DEFAULT_FTP_PORT,
			usernameA.c_str(), passwordA.c_str(),
			INTERNET_SERVICE_FTP, INTERNET_FLAG_PASSIVE, 0);
				if (!hConnect) {
			throw Exception("Failed to connect to FTP server");
		}
		
		// Check if we should stop before uploading
		if (!m_isRunning) {
			InternetCloseHandle(hConnect);
			InternetCloseHandle(hInternet);
			return false;
		}
		
		// Change to target directory if specified
		String ftpPath = edtFTPPath->Text.Trim();
		if (!ftpPath.IsEmpty() && ftpPath != "/") {
			AnsiString ftpPathA = ftpPath;
			FtpSetCurrentDirectoryA(hConnect, ftpPathA.c_str());
		}
		
		// Create subdirectories on FTP server if needed
		String remotePath = fileName;
		if (remotePath.Pos("\\") > 0) {
			// Extract directory path and create it on FTP server
			String dirPath = ExtractFilePath(remotePath);
			CreateFTPDirectoryPath(hConnect, dirPath);
		}
				// Upload the file
		AnsiString localFileA = localFilePath;
		AnsiString remoteFileA = remotePath;
		// Replace backslashes with forward slashes for FTP
		TReplaceFlags flags;
		flags << rfReplaceAll;
		remoteFileA = StringReplace(remoteFileA, "\\", "/", flags);
		
		if (FtpPutFileA(hConnect, localFileA.c_str(), remoteFileA.c_str(), 
						FTP_TRANSFER_TYPE_BINARY, 0)) {
			success = true;
		}
		
	} catch (const Exception& e) {
		LogMessage("FTP transfer error: " + e.Message, "ERROR");
	}
	
	// Cleanup
	if (hConnect) InternetCloseHandle(hConnect);
	if (hInternet) InternetCloseHandle(hInternet);
		return success;
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::CreateFTPDirectoryPath(HINTERNET hConnect, const String& dirPath)
{
	if (dirPath.IsEmpty() || dirPath == "/" || dirPath == "\\") {
		return true;
	}
	
	// Split the path into individual directories
	TStringList* dirs = new TStringList();
	try {
		String remainingPath = dirPath;
		String currentPath = "";
		
		// Remove leading/trailing slashes and backslashes
		remainingPath = remainingPath.Trim();
		if (remainingPath.Pos("\\") == 1 || remainingPath.Pos("/") == 1) {
			remainingPath = remainingPath.SubString(2, remainingPath.Length());
		}
		if (remainingPath.Length() > 0 && 
			(remainingPath[remainingPath.Length()] == '\\' || remainingPath[remainingPath.Length()] == '/')) {
			remainingPath = remainingPath.SubString(1, remainingPath.Length() - 1);
		}
		
		// Split path by directory separators
		while (!remainingPath.IsEmpty()) {
			int pos = remainingPath.Pos("\\");
			if (pos == 0) pos = remainingPath.Pos("/");
			
			String dirName;
			if (pos > 0) {
				dirName = remainingPath.SubString(1, pos - 1);
				remainingPath = remainingPath.SubString(pos + 1, remainingPath.Length());
			} else {
				dirName = remainingPath;
				remainingPath = "";
			}
			
			if (!dirName.IsEmpty()) {
				dirs->Add(dirName);
			}
		}
		
		// Create each directory level progressively
		for (int i = 0; i < dirs->Count; i++) {
			if (i == 0) {
				currentPath = dirs->Strings[i];
			} else {
				currentPath = currentPath + "/" + dirs->Strings[i];
			}
			
			// Try to create the directory (ignore errors if it already exists)
			AnsiString currentPathA = currentPath;
			FtpCreateDirectoryA(hConnect, currentPathA.c_str());
		}
		
		delete dirs;
		return true;
		
	} catch (...) {
		delete dirs;
		return false;
	}
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::CreateSFTPDirectoryPath(const String& dirPath)
{
	if (dirPath.IsEmpty() || dirPath == "/" || dirPath == "\\") {
		return true;
	}
	
#ifdef USE_LIBSSH2
	// Implementation using libssh2 for SFTP directory creation
	// This would be similar to the transfer method but focuses on mkdir operations
	// For brevity, this is a simplified version
	return true; // Assume directories exist or will be created during transfer
#else
	// Fallback implementation using WinSCP automation
	try {
		String server = edtFTPServer->Text;
		String username = edtUsername->Text;
		String password = edtPassword->Text;
		
		// Replace backslashes with forward slashes
		TReplaceFlags flags;
		flags << rfReplaceAll;
		String remotePath = StringReplace(dirPath, "\\", "/", flags);
		
		// Create a temporary WinSCP script to create directories
		String tempScript = GetTempDir() + "sftp_mkdir.txt";
		FILE* file = fopen(AnsiString(tempScript).c_str(), "w");
		if (file) {
			fprintf(file, "open sftp://%s:%s@%s\n", 
				AnsiString(username).c_str(),
				AnsiString(password).c_str(),
				AnsiString(server).c_str());
			fprintf(file, "mkdir \"%s\"\n", AnsiString(remotePath).c_str());
			fprintf(file, "exit\n");
			fclose(file);
		}
		
		// Execute WinSCP with the script
		String winscp = "winscp.com"; // Assumes WinSCP is in PATH
		String cmdLine = winscp + " /script=\"" + tempScript + "\"";
		
		STARTUPINFOA si;
		PROCESS_INFORMATION pi;
		ZeroMemory(&si, sizeof(si));
		si.cb = sizeof(si);
		si.dwFlags = STARTF_USESHOWWINDOW;
		si.wShowWindow = SW_HIDE;
		ZeroMemory(&pi, sizeof(pi));
		
		bool success = false;
		if (CreateProcessA(NULL, AnsiString(cmdLine).c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
			WaitForSingleObject(pi.hProcess, 15000); // 15 second timeout
			DWORD exitCode;
			GetExitCodeProcess(pi.hProcess, &exitCode);
			CloseHandle(pi.hProcess);
			CloseHandle(pi.hThread);
			
			success = (exitCode == 0);
		}
		
		// Clean up temp file
		DeleteFileA(AnsiString(tempScript).c_str());
		
		return success;
		
	} catch (const Exception& e) {
		LogMessage("SFTP mkdir error: " + e.Message, "WARNING");
		return false; // Non-fatal, continue with transfer
	}
#endif
}
//---------------------------------------------------------------------------

void TFTPSyncForm::ScanDirectoryRecursive(const String& directory, int& filesFound, int& filesTransferred)
{
	if (!m_isRunning) return;
	
	WIN32_FIND_DATAW findData;
	String searchPattern = directory + "\\*.*";
	HANDLE hFind = FindFirstFileW(searchPattern.c_str(), &findData);
	
	if (hFind != INVALID_HANDLE_VALUE) {
		do {
			if (!m_isRunning) break;
			
			String itemName = String(findData.cFileName);
			
			// Skip current and parent directory entries
			if (itemName == "." || itemName == "..") {
				continue;
			}
			
			String fullPath = directory + "\\" + itemName;
			
			// Check if it's a directory
			if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
				// Skip system and hidden directories
				if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM) &&
					!(findData.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) {
					
					LogMessage("Scanning subdirectory: " + itemName, "INFO");
					
					// Recursively scan the subdirectory
					ScanDirectoryRecursive(fullPath, filesFound, filesTransferred);
				}
			}
			// It's a file
			else {
				// Skip system and hidden files
				if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM) &&
					!(findData.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) {
					
					filesFound++;
					
					// Get relative path from source directory for FTP upload
					String sourcePath = edtSourcePath->Text;
					String relativePath = fullPath;
					if (relativePath.Pos(sourcePath) == 1) {
						relativePath = relativePath.SubString(sourcePath.Length() + 2, relativePath.Length());
					}
							LogMessage("Found file: " + relativePath, "INFO");
					
					// Try to transfer the file (use SFTP or FTP based on user selection)
					bool transferSuccess;
					if (chkUseSFTP->Checked) {
						transferSuccess = TransferFileToSFTP(fullPath, relativePath);
					} else {
						transferSuccess = TransferFileToFTP(fullPath, relativePath);
					}
					
					if (transferSuccess) {
						filesTransferred++;
						String protocol = chkUseSFTP->Checked ? "SFTP" : "FTP";
						LogMessage("Successfully transferred via " + protocol + ": " + relativePath, "SUCCESS");
								// Delete the file after successful transfer
						if (DeleteFileW(fullPath.c_str())) {
							LogMessage("Deleted local file: " + relativePath, "INFO");
						} else {
							LogMessage("Warning: Could not delete local file: " + relativePath, "WARNING");
						}
					} else {
						LogMessage("Failed to transfer: " + relativePath, "ERROR");
					}
					
					// Update progress based on files processed
					int progress = 25 + (filesTransferred * 50 / (filesFound + 1));
					if (progress > 90) progress = 90; // Reserve 100% for completion
					UpdateProgress(progress);
				}
			}
			
		} while (FindNextFileW(hFind, &findData) && m_isRunning);
		
		FindClose(hFind);
	}
		// After processing files, try to remove empty directories
	if (m_isRunning && directory != edtSourcePath->Text) {
		// Check if directory is empty and remove it
		String checkPattern = directory + "\\*.*";
		WIN32_FIND_DATAW findDataCheck;
		HANDLE hCheck = FindFirstFileW(checkPattern.c_str(), &findDataCheck);
		bool isEmpty = true;
				if (hCheck != INVALID_HANDLE_VALUE) {
			do {
				String checkName = String(findDataCheck.cFileName);
				if (checkName != "." && checkName != "..") {
					isEmpty = false;
					break;
				}
			} while (FindNextFileW(hCheck, &findDataCheck));
			FindClose(hCheck);
		}
				if (isEmpty) {
			if (RemoveDirectoryW(directory.c_str())) {
				String relativePath = directory;
				String sourcePath = edtSourcePath->Text;
				if (relativePath.Pos(sourcePath) == 1) {
					relativePath = relativePath.SubString(sourcePath.Length() + 2, relativePath.Length());
				}
				LogMessage("Removed empty directory: " + relativePath, "INFO");
			}
		}
	}
}
//---------------------------------------------------------------------------

bool TFTPSyncForm::TransferFileToSFTP(const String& localFilePath, const String& fileName)
{
#ifdef USE_LIBSSH2
	// Implementation using libssh2 for SFTP transfer
	LIBSSH2_SESSION *session = NULL;
	LIBSSH2_SFTP *sftp_session = NULL;
	LIBSSH2_SFTP_HANDLE *sftp_handle = NULL;
	int sock = -1;
	bool success = false;
	
	try {
		// Initialize libssh2
		int rc = libssh2_init(0);
		if (rc != 0) {
			throw Exception("Failed to initialize libssh2");
		}
		
		// Create socket and connect
		struct sockaddr_in sin;
		sock = socket(AF_INET, SOCK_STREAM, 0);
		sin.sin_family = AF_INET;
		sin.sin_port = htons(22); // Default SFTP port
		sin.sin_addr.s_addr = inet_addr(AnsiString(edtFTPServer->Text).c_str());
		
		if (connect(sock, (struct sockaddr*)(&sin), sizeof(struct sockaddr_in)) != 0) {
			throw Exception("Failed to connect to SFTP server");
		}
		
		// Create SSH session
		session = libssh2_session_init();
		if (!session) {
			throw Exception("Failed to initialize SSH session");
		}
		
		// Start up SSH session
		rc = libssh2_session_handshake(session, sock);
		if (rc) {
			throw Exception("SSH handshake failed");
		}
		
		// Authenticate
		rc = libssh2_userauth_password(session, 
			AnsiString(edtUsername->Text).c_str(),
			AnsiString(edtPassword->Text).c_str());
		if (rc) {
			throw Exception("SFTP authentication failed");
		}
		
		// Initialize SFTP session
		sftp_session = libssh2_sftp_init(session);
		if (!sftp_session) {
			throw Exception("Failed to initialize SFTP session");
		}
				// Create remote file path
		String remotePath = edtFTPPath->Text;
		if (remotePath.Length() > 0 && remotePath[remotePath.Length()] != '/') {
			remotePath += "/";
		}
		remotePath += fileName;
		// Replace backslashes with forward slashes for SFTP
		TReplaceFlags flags;
		flags << rfReplaceAll;
		remotePath = StringReplace(remotePath, "\\", "/", flags);
		
		// Create directories if needed
		CreateSFTPDirectoryPath(ExtractFilePath(remotePath));
		
		// Open remote file for writing
		sftp_handle = libssh2_sftp_open(sftp_session, AnsiString(remotePath).c_str(),
			LIBSSH2_FXF_WRITE|LIBSSH2_FXF_CREAT|LIBSSH2_FXF_TRUNC,
			LIBSSH2_SFTP_S_IRUSR|LIBSSH2_SFTP_S_IWUSR|
			LIBSSH2_SFTP_S_IRGRP|LIBSSH2_SFTP_S_IROTH);
		
		if (!sftp_handle) {
			throw Exception("Failed to create remote file");
		}
		
		// Open local file
		FILE* localFile = fopen(AnsiString(localFilePath).c_str(), "rb");
		if (!localFile) {
			throw Exception("Failed to open local file");
		}
		
		// Transfer file data
		char buffer[8192];
		size_t nread;
		while ((nread = fread(buffer, 1, sizeof(buffer), localFile)) > 0) {
			char* ptr = buffer;
			size_t total_written = 0;
			
			while (total_written < nread) {
				ssize_t written = libssh2_sftp_write(sftp_handle, ptr, nread - total_written);
				if (written < 0) {
					fclose(localFile);
					throw Exception("SFTP write error");
				}
				total_written += written;
				ptr += written;
			}
		}
		
		fclose(localFile);
		success = true;
		
	} catch (const Exception& e) {
		LogMessage("SFTP transfer error: " + e.Message, "ERROR");
	}
	
	// Cleanup
	if (sftp_handle) libssh2_sftp_close(sftp_handle);
	if (sftp_session) libssh2_sftp_shutdown(sftp_session);
	if (session) {
		libssh2_session_disconnect(session, "Normal Shutdown");
		libssh2_session_free(session);
	}
	if (sock != -1) closesocket(sock);
	libssh2_exit();
		return success;
#else
	// Fallback implementation using WinSCP automation or system commands
	try {
		String server = edtFTPServer->Text;
		String username = edtUsername->Text;
		String password = edtPassword->Text;
		String remotePath = edtFTPPath->Text;
		if (remotePath.Length() > 0 && remotePath[remotePath.Length()] != '/') {
			remotePath += "/";
		}
		remotePath += fileName;
		
		// Replace backslashes with forward slashes
		TReplaceFlags flags;
		flags << rfReplaceAll;
		remotePath = StringReplace(remotePath, "\\", "/", flags);
		
		// Create a temporary WinSCP script
		String tempScript = GetTempDir() + "sftp_upload.txt";
		FILE* file = fopen(AnsiString(tempScript).c_str(), "w");
		if (file) {
			fprintf(file, "open sftp://%s:%s@%s\n", 
				AnsiString(username).c_str(),
				AnsiString(password).c_str(),
				AnsiString(server).c_str());
			fprintf(file, "put \"%s\" \"%s\"\n", 
				AnsiString(localFilePath).c_str(),
				AnsiString(remotePath).c_str());
			fprintf(file, "exit\n");
			fclose(file);
		}
		
		// Execute WinSCP with the script
		String winscp = "winscp.com"; // Assumes WinSCP is in PATH
		String cmdLine = winscp + " /script=\"" + tempScript + "\" /log=\"" + 
			GetTempDir() + "sftp_log.txt\"";
		
		STARTUPINFOA si;
		PROCESS_INFORMATION pi;
		ZeroMemory(&si, sizeof(si));
		si.cb = sizeof(si);
		si.dwFlags = STARTF_USESHOWWINDOW;
		si.wShowWindow = SW_HIDE;
		ZeroMemory(&pi, sizeof(pi));
		
		bool success = false;
		if (CreateProcessA(NULL, AnsiString(cmdLine).c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
			WaitForSingleObject(pi.hProcess, 30000); // 30 second timeout
			DWORD exitCode;
			GetExitCodeProcess(pi.hProcess, &exitCode);
			CloseHandle(pi.hProcess);
			CloseHandle(pi.hThread);
			
			success = (exitCode == 0);
		}
		
		// Clean up temp files
		DeleteFileA(AnsiString(tempScript).c_str());
		DeleteFileA(AnsiString(GetTempDir() + "sftp_log.txt").c_str());
		
		if (!success) {
			throw Exception("SFTP transfer failed");
		}
		
		return true;
		
	} catch (const Exception& e) {
		throw Exception("SFTP transfer failed: " + e.Message + 
			"\nNote: SFTP support requires WinSCP to be installed and in PATH");
	}
#endif
}
//---------------------------------------------------------------------------

void __fastcall TFTPSyncForm::chkUseSFTPClick(TObject *Sender)
{
	(void)Sender; // Suppress unused parameter warning
	
	// Update button caption based on protocol selection
	if (chkUseSFTP->Checked) {
		btnTestFTP->Caption = "Test SFTP Connection";
	} else {
		btnTestFTP->Caption = "Test FTP Connection";
	}
	
	// Log the protocol change
	String protocol = chkUseSFTP->Checked ? "SFTP" : "FTP";
	LogMessage("Protocol changed to: " + protocol, "INFO");
}
//---------------------------------------------------------------------------

String TFTPSyncForm::GetTempDir()
{
	wchar_t tempPath[MAX_PATH];
	DWORD result = GetTempPathW(MAX_PATH, tempPath);
	if (result == 0) {
		return "C:\\Temp\\"; // Fallback
	}
	return String(tempPath);
}
//---------------------------------------------------------------------------
