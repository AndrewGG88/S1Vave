; Inno Setup Script for S1Vave Native Plugin (VST3 + Standalone + Factory Sound Bank)
#ifndef MyAppVersion
  #define MyAppVersion "3.0.1"
#endif

[Setup]
AppName=S1Vave
AppVerName=S1Vave v{#MyAppVersion}
AppId={{7E8A3D41-B6F2-4D9C-9C18-531F0A2B9E03}
AppVersion={#MyAppVersion}
AppPublisher=Andrew GG
AppPublisherURL=https://github.com/AndrewGG88/S1Vave
AppSupportURL=https://github.com/AndrewGG88/S1Vave
AppUpdatesURL=https://github.com/AndrewGG88/S1Vave/releases
DefaultDirName={autopf}\S1Vave
DefaultGroupName=S1Vave
OutputBaseFilename=S1Vave-Windows-Setup
LicenseFile=..\..\..\LICENSE
Compression=lzma2/max
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
DisableDirPage=yes
WizardStyle=modern
ChangesAssociations=no
UsedUserAreasWarning=no
UninstallDisplayName=S1Vave v{#MyAppVersion}

[Types]
Name: "full"; Description: "Full installation (recommended)"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Components]
Name: "vst3"; Description: "S1Vave Native VST3 Plugin (64-bit)"; Types: full custom
Name: "standalone"; Description: "S1Vave Standalone Application"; Types: full custom
Name: "banks"; Description: "Factory V3.0 Sound Bank (s1vave_factory_v3.fxb)"; Types: full

[Tasks]
Name: "desktopicon"; Description: "Create a &desktop shortcut for S1Vave Standalone"; GroupDescription: "Additional icons:"; Components: standalone; Flags: unchecked

[InstallDelete]
; Remove legacy vibe-host s1vave copies to avoid duplicate plugins when installing native VST3
Type: filesandordirs; Name: "{commoncf64}\VST3\s1vave.vst3"; Components: vst3
Type: filesandordirs; Name: "{commoncf64}\CLAP\s1vave.clap"; Components: vst3
Type: filesandordirs; Name: "{commoncf64}\CLAP\s1vave.editor"; Components: vst3

[Files]
; Native VST3 Plugin
Source: "stage\S1Vave.vst3\*"; DestDir: "{commoncf64}\VST3\S1Vave.vst3"; Components: vst3; Flags: ignoreversion recursesubdirs createallsubdirs

; Standalone Application & Docs
Source: "stage\S1Vave.exe"; DestDir: "{autopf}\S1Vave"; Components: standalone; Flags: ignoreversion
Source: "stage\INSTALL_GUIDE.md"; DestDir: "{autopf}\S1Vave"; Components: standalone; Flags: ignoreversion
Source: "..\..\..\LICENSE"; DestDir: "{autopf}\S1Vave"; Components: standalone; Flags: ignoreversion

; Official Factory Sound Bank
Source: "stage\s1vave_factory_v3.fxb"; DestDir: "{userdocs}\S1Vave"; Components: banks; Flags: ignoreversion

[Icons]
Name: "{group}\S1Vave Standalone"; Filename: "{autopf}\S1Vave\S1Vave.exe"; Components: standalone
Name: "{group}\Install Guide"; Filename: "{autopf}\S1Vave\INSTALL_GUIDE.md"; Components: standalone
Name: "{group}\Uninstall S1Vave"; Filename: "{uninstallexe}"
Name: "{autodesktop}\S1Vave"; Filename: "{autopf}\S1Vave\S1Vave.exe"; Tasks: desktopicon; Components: standalone

[Dirs]
Name: "{userdocs}\S1Vave"; Components: banks
