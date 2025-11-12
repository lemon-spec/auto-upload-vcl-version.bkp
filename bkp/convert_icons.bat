@echo off
echo Converting SVG icons to required formats...
echo.

REM Check if Inkscape is available (common SVG converter)
where inkscape >nul 2>nul
if %errorlevel% equ 0 (
    echo Using Inkscape to convert SVG files...
    
    REM Convert main app icon to different sizes for ICO
    inkscape "app_icon_256.svg" --export-png="app_icon_256.png" --export-width=256 --export-height=256
    inkscape "app_icon_256.svg" --export-png="app_icon_48.png" --export-width=48 --export-height=48
    inkscape "app_icon_256.svg" --export-png="app_icon_32.png" --export-width=32 --export-height=32
    inkscape "app_icon_256.svg" --export-png="app_icon_16.png" --export-width=16 --export-height=16
    
    REM Convert logos
    inkscape "logo_150x150.svg" --export-png="logo_150x150.png" --export-width=150 --export-height=150
    inkscape "logo_44x44.svg" --export-png="logo_44x44.png" --export-width=44 --export-height=44
    
    echo.
    echo PNG files created successfully!
    echo.
    echo To create ICO file, use online converter or ImageMagick:
    echo magick app_icon_256.png app_icon_48.png app_icon_32.png app_icon_16.png app_icon.ico
    
) else (
    echo Inkscape not found. Please:
    echo 1. Install Inkscape from https://inkscape.org/
    echo 2. Or use online SVG to PNG converter
    echo 3. Or open SVG files in browser and save as PNG
)

echo.
echo Alternative online converters:
echo - https://cloudconvert.com/svg-to-png
echo - https://convertio.co/svg-png/
echo - https://www.iloveimg.com/svg-to-jpg

pause
