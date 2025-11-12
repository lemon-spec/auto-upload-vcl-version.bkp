@echo off
echo FTP File Sync Pro - Quick SFTP Setup (WinSCP)
echo =============================================
echo.

echo Checking for WinSCP installation...
where winscp.com >nul 2>&1
if %errorlevel%==0 (
    echo WinSCP found in PATH - SFTP ready!
    goto :build_app
)

echo Checking common WinSCP locations...
set WINSCP_PATHS[0]="C:\Program Files (x86)\WinSCP\winscp.com"
set WINSCP_PATHS[1]="C:\Program Files\WinSCP\winscp.com"
set WINSCP_PATHS[2]="%LOCALAPPDATA%\Programs\WinSCP\winscp.com"

for /L %%i in (0,1,2) do (
    call set "WINSCP_PATH=%%WINSCP_PATHS[%%i]%%"
    call set "WINSCP_PATH=%%WINSCP_PATH:"=%%"
    if exist "!WINSCP_PATH!" (
        echo WinSCP found at: !WINSCP_PATH!
        goto :found_winscp
    )
)

echo WinSCP not found. Installing WinSCP...
echo.
echo Attempting to install via Windows Package Manager...
winget install WinSCP.WinSCP
if errorlevel 1 (
    echo.
    echo Windows Package Manager failed. Please install WinSCP manually:
    echo 1. Go to https://winscp.net/
    echo 2. Download and install WinSCP
    echo 3. Ensure winscp.com is in your PATH
    echo.
    pause
    exit /b 1
)

:found_winscp
echo.
echo WinSCP is available - SFTP support ready!

:build_app
echo.
echo Building FTP File Sync Pro...
msbuild FTPSyncPro.cbproj /p:Configuration=Release /p:Platform=Win32
if errorlevel 1 (
    echo.
    echo Build failed. Please check for compilation errors.
    pause
    exit /b 1
)

echo.
echo Success! FTP File Sync Pro built with SFTP support.
echo.
echo You can now:
echo 1. Run the application
echo 2. Check "Use SFTP" for secure transfers
echo 3. Test SFTP connections
echo 4. Save SFTP sessions
echo.
echo Press any key to launch the application...
pause

if exist "Win32\Release\FTPSyncPro.exe" (
    start Win32\Release\FTPSyncPro.exe
) else if exist "Release\FTPSyncPro.exe" (
    start Release\FTPSyncPro.exe
) else (
    echo Could not find built executable. Please check build output.
    pause
)
