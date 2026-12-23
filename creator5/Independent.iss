[Setup]
AppName=Creator 5 Mixed (unofficial)
AppVersion=1.7.15.2
DefaultDirName={localappdata}\Programs\Creator5Mixed
DisableDirPage=yes
UsePreviousAppDir=no
PrivilegesRequired=lowest
OutputDir=.
OutputBaseFilename=Creator5Mixed-Independent-Setup
Compression=lzma2/fast
ArchitecturesAllowed=x64compatible
[Dirs]
Name: "{app}\{#GuiFolder}data_dir"; Flags: uninsneveruninstall
[Files]
Source: "..\stage\*"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs ignoreversion
[Icons]
Name: "{userprograms}\Creator 5 Mixed"; Filename: "{app}\Creator5Mixed.exe"; WorkingDir: "{app}"
Name: "{userdesktop}\Creator 5 Mixed"; Filename: "{app}\Creator5Mixed.exe"; WorkingDir: "{app}"
