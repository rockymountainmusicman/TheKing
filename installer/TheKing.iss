; Inno Setup script, built by the CI workflow (see .github/workflows/build.yml)
[Setup]
AppId={{DF7404B5-3B4F-48EE-9C6F-DA6448B3FCBD}
AppName=The King
AppVersion=0.1.0
AppPublisher=TheKing Audio
DefaultDirName={autopf}\The King
DisableProgramGroupPage=yes
SourceDir=..
OutputDir=installer\Output
OutputBaseFilename=TheKing-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin

[Types]
Name: "full"; Description: "Full installation"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Components]
Name: "vst3"; Description: "VST3 plugin"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "Standalone application"; Types: full

[Files]
Source: "dist\VST3\The King.vst3\*"; DestDir: "{commoncf64}\VST3\The King.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion; Components: vst3
Source: "dist\Standalone\The King.exe"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist; Components: standalone

[Icons]
Name: "{autoprograms}\The King"; Filename: "{app}\The King.exe"; Components: standalone
