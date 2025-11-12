# Icon Creation Guide

## Created Files:

### SVG Source Files:
1. `app_icon_256.svg` - Main application icon (256x256)
2. `logo_150x150.svg` - UWP logo (150x150) 
3. `logo_44x44.svg` - Small logo (44x44)

### Conversion Options:

## Option 1: Using Inkscape (Recommended)
1. Download Inkscape: https://inkscape.org/
2. Run `convert_icons.bat` 
3. Creates PNG files automatically

## Option 2: Online Converters
1. Upload SVG files to:
   - https://cloudconvert.com/svg-to-png
   - https://convertio.co/svg-png/
   - https://www.iloveimg.com/svg-to-jpg

## Option 3: Browser Method (Quick)
1. Open each SVG file in web browser
2. Right-click → "Save image as" → PNG
3. Rename to correct sizes

## Option 4: Create ICO file
After getting PNG files, create ICO:
- Online: https://icoconvert.com/
- Upload the 256x256, 48x48, 32x32, 16x16 PNG files
- Download the combined ICO file

## Usage in RAD Studio:
1. Copy the ICO file to your project folder
2. In RAD Studio, right-click project → Properties
3. Go to Application → Icons
4. Load your ICO file
5. Rebuild project

## Icon Design:
- Blue gradient background (professional)
- White "FTP" text
- Sync arrows on main icon
- Connection dots on 150x150 version
- Optimized for each size
