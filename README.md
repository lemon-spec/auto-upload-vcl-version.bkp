# FTP File Sync Pro - VCL Version

This is a professional VCL (Visual Component Library) version of the FTP File Sync application, designed to match the professional appearance of the FileMod application.

## Features

- **Professional VCL Interface**: Uses Embarcadero RAD Studio VCL framework for native Windows appearance
- **Organized Layout**: Grouped sections with proper typography and spacing
- **Native Windows Theming**: Automatically uses Windows visual styles
- **No Title Truncation**: Proper window title handling like the FileMod example

## Key Improvements over Win32 API Version

1. **VCL Framework**: Uses the same professional framework as FileMod
2. **TGroupBox Components**: Organized sections with bold headers
3. **Tahoma Font**: Professional typography matching Windows standards
4. **Proper Anchoring**: Responsive layout that resizes properly
5. **Native Controls**: TMemo, TEdit, TButton, etc. with proper theming
6. **Menu System**: Professional menu bar with keyboard shortcuts
7. **Status Bar**: Multi-panel status bar for better user feedback

## Building

### Requirements
- Embarcadero RAD Studio (C++Builder)
- Windows SDK
- VCL Framework

### Steps
1. Open `FTPSyncPro.cbproj` in RAD Studio
2. Build the project (Build > Build FTPSyncPro)
3. The executable will be created in the project directory

## Files Structure

- `FTPSyncPro.cpp` - Main application entry point
- `FTPSyncMain.h` - Main form header
- `FTPSyncMain.cpp` - Main form implementation  
- `FTPSyncMain.dfm` - Visual form designer file
- `FTPSyncPro.cbproj` - RAD Studio project file

## Why This Approach Works Better

The VCL framework provides:
- **Automatic Windows theming** (no custom drawing needed)
- **Professional font rendering** (built-in Tahoma/Segoe UI support)
- **Proper DPI scaling** (handles high-DPI displays automatically)
- **Native control behavior** (proper tab order, keyboard navigation)
- **Visual form designer** (easy to modify layout)
- **Memory management** (automatic cleanup of VCL objects)

This is the same approach used by the FileMod application, which is why it looks professional and doesn't have the title truncation issues.
