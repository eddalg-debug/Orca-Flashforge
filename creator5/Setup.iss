[Setup]
AppName=Creator 5 Mixed (unofficial)
AppVersion=1.7.15.1
DefaultDirName={localappdata}\Programs\Creator5Mixed
PrivilegesRequired=lowest
OutputDir=.
OutputBaseFilename=Creator5Mixed-Setup
Compression=lzma2
ArchitecturesAllowed=x64compatible
[Files]
Source: "source\stage\*"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs ignoreversion
[Icons]
Name: "{userprograms}\Creator 5 Mixed"; Filename: "{app}\{#Gui}"; WorkingDir: "{app}"
