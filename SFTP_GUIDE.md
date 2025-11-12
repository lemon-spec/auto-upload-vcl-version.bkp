# FTP File Sync Pro - SFTP Support

## Overview

FTP File Sync Pro now supports both **FTP** and **SFTP** protocols! This professional-grade enhancement allows secure file synchronization using SSH File Transfer Protocol (SFTP) in addition to traditional FTP.

## Key Features

### 🔐 **SFTP Security**
- Secure file transfers using SSH encryption
- Password authentication over encrypted connection
- Default SFTP port 22 support

### 🎛️ **Protocol Selection**
- Simple checkbox to switch between FTP and SFTP
- Per-session protocol selection (saved in session files)
- Dynamic UI updates based on selected protocol

### 💾 **Session Management**
- SFTP/FTP choice saved in session files (.ftp)
- Load existing sessions with preserved protocol settings
- Multi-session support with independent protocol selection

### 🔒 **Safety Features**
- Protocol selection locked during sync operations
- Comprehensive error handling for both protocols
- Detailed logging for both FTP and SFTP operations

## Quick Start (No Dependencies Required)

**For immediate SFTP functionality without compilation setup:**

1. **Install WinSCP** (5 minutes)
   ```bash
   # Download and install WinSCP from https://winscp.net/
   # Or use Windows Package Manager:
   winget install WinSCP.WinSCP
   ```

2. **Build and run the application**
   - The application will automatically detect WinSCP
   - SFTP functionality works immediately via WinSCP automation
   - No additional libraries or compilation flags needed

3. **Test SFTP connection**
   - Check "Use SFTP" checkbox
   - Click "Test SFTP Connection"
   - Start file synchronization

## Setup Requirements

### Option 1: Full libssh2 Support (Recommended for Enterprise)

For production deployments with native SFTP support:

1. **Install libssh2 development libraries**
   
   **Option A: Using vcpkg (Recommended)**
   ```bash
   # First, install vcpkg if not already installed
   git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
   cd C:\vcpkg
   .\bootstrap-vcpkg.bat
   
   # Add vcpkg to PATH or use full path
   C:\vcpkg\vcpkg install libssh2:x86-windows
   ```
   
   **Option B: Pre-compiled binaries**
   - Download from: https://www.libssh2.org/
   - Extract to `C:\libssh2\` 
   - Add include and lib paths to project
   
   **Option C: Build from source**
   - Download source from GitHub: https://github.com/libssh2/libssh2
   - Use CMake to build for Win32
   - Configure with OpenSSL or WinCNG backend

2. **Enable libssh2 compilation**
   - Add `USE_LIBSSH2` to preprocessor definitions in C++Builder
   - Project → Options → C++ Compiler → Preprocessor → Defines: `USE_LIBSSH2`
   - Link libraries: `libssh2.lib`, `ws2_32.lib`, `crypt32.lib`
   - Include paths: Add libssh2 headers directory
   - Library paths: Add libssh2 lib directory

3. **Build configuration**
   ```cpp
   // In project settings, add:
   #define USE_LIBSSH2
   ```

### Option 2: WinSCP Automation (Easy Setup)

For quick deployment without additional dependencies:

1. **Install WinSCP**
   - Download from: https://winscp.net/
   - Ensure `winscp.com` is in system PATH

2. **Automatic fallback**
   - Application automatically uses WinSCP automation when libssh2 not available
   - Provides full SFTP functionality through WinSCP scripting
   - No additional compilation requirements

## Usage Instructions

### 1. **Basic SFTP Configuration**
   - Enter SFTP server hostname/IP in "FTP Server" field
   - Provide SSH username and password
   - Set remote directory path (use forward slashes)
   - **Check "Use SFTP" checkbox**

### 2. **Test Connection**
   - Click "Test SFTP Connection" (button updates automatically)
   - Verify successful authentication and connection
   - Check activity log for detailed connection information

### 3. **Session Management**
   - Save SFTP sessions: File → Save Session As...
   - Load existing sessions: File → Open Session...
   - Protocol choice preserved in session files

### 4. **Sync Operations**
   - All standard sync features work with SFTP
   - Recursive directory scanning and upload
   - File deletion after successful transfer
   - Progress monitoring and logging

## Configuration Examples

### SFTP Session Configuration
```
[FTPSyncSession]
SessionName=Production SFTP
FTPServer=secure.example.com
Username=deploy
Password=your_password
FTPPath=/var/www/uploads
SourcePath=C:\LocalFiles
Interval=30
UseSFTP=1
```

### FTP Session Configuration
```
[FTPSyncSession]
SessionName=Legacy FTP
FTPServer=ftp.example.com
Username=ftpuser
Password=ftppass
FTPPath=/public_html
SourcePath=C:\WebContent
Interval=60
UseSFTP=0
```

## Security Considerations

### 🔐 **SFTP Advantages**
- All data encrypted in transit
- Password protection over secure channel
- Host key verification (future enhancement)
- Standard SSH port 22

### ⚠️ **Security Notes**
- Passwords stored in session files (consider encryption in production)
- Use strong SSH passwords and consider key-based authentication
- Firewall configuration may require SSH port (22) access
- Test connections in secure environments first

## Troubleshooting

### Common SFTP Issues

1. **"SFTP connection failed"**
   - Verify SSH server is running on target host
   - Check firewall allows port 22
   - Confirm username/password credentials

2. **"SFTP support requires WinSCP"**
   - Install WinSCP and ensure it's in PATH
   - Or compile with libssh2 support

3. **"SSH handshake failed"**
   - Verify server supports SFTP protocol
   - Check for host key verification issues
   - Ensure SSH server allows password authentication

### FTP Compatibility
- All existing FTP functionality preserved
- Seamless switching between protocols
- Session files backward compatible

## Development Notes

### Architecture
- Protocol abstraction layer for FTP/SFTP
- Unified transfer interface
- Fallback mechanisms for dependency resolution
- Thread-safe implementation

### Future Enhancements
- SSH key-based authentication
- Host key verification and management
- SFTP batch operations optimization
- Progress callbacks for large files
- Connection pooling for multiple sessions

## Support

For technical support and feature requests:
- Check activity logs for detailed error information
- Test with FTP first to isolate SFTP-specific issues
- Verify WinSCP installation for automation mode
- Ensure proper SSH server configuration

---

**FTP File Sync Pro** - Professional file synchronization with enterprise-grade SFTP support! 🚀
