@echo off
echo FTP File Sync Pro - SFTP Setup Helper
echo =====================================
echo.

set VCPKG_ROOT=C:\vcpkg
set CURRENT_DIR=%cd%

echo Checking for vcpkg installation...
if exist "%VCPKG_ROOT%\vcpkg.exe" (
    echo vcpkg found at %VCPKG_ROOT%
    goto :install_libssh2
) else (
    echo vcpkg not found. Installing vcpkg...
    goto :install_vcpkg
)

:install_vcpkg
echo.
echo Installing vcpkg to %VCPKG_ROOT%...
if exist "%VCPKG_ROOT%" (
    echo Removing existing vcpkg directory...
    rmdir /s /q "%VCPKG_ROOT%"
)

echo Cloning vcpkg repository...
git clone https://github.com/Microsoft/vcpkg.git "%VCPKG_ROOT%"
if errorlevel 1 (
    echo Error: Failed to clone vcpkg. Please ensure git is installed.
    pause
    exit /b 1
)

echo Bootstrapping vcpkg...
cd "%VCPKG_ROOT%"
call bootstrap-vcpkg.bat
if errorlevel 1 (
    echo Error: Failed to bootstrap vcpkg.
    pause
    exit /b 1
)

:install_libssh2
echo.
echo Installing libssh2 for x86-windows...
cd "%VCPKG_ROOT%"
vcpkg install libssh2:x86-windows
if errorlevel 1 (
    echo Error: Failed to install libssh2.
    pause
    exit /b 1
)

echo.
echo Success! libssh2 has been installed.
echo.
echo Next steps:
echo 1. Add USE_LIBSSH2 to your C++Builder project preprocessor definitions
echo 2. Add these library paths to your project:
echo    - Include: %VCPKG_ROOT%\installed\x86-windows\include
echo    - Library: %VCPKG_ROOT%\installed\x86-windows\lib
echo 3. Link these libraries: libssh2.lib ws2_32.lib crypt32.lib
echo.
echo Press any key to open the vcpkg directory...
pause
explorer "%VCPKG_ROOT%\installed\x86-windows"

cd "%CURRENT_DIR%"
echo.
echo Setup complete! You can now build FTP File Sync Pro with native SFTP support.
pause
