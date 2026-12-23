$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
function RunTool($exe,[string[]]$arguments) {
 & $exe @arguments
 if ($LASTEXITCODE -ne 0) { throw "$exe failed with exit code $LASTEXITCODE" }
}
RunTool python @('apply.py','..')
Set-Location ..
$gen='Visual Studio 17 2022'
$root=$pwd.Path.Replace('\','/')
$prefix="$root/deps/build/OrcaSlicer_dep"
RunTool cmake @('-S','deps','-B','deps/build','-G',$gen,'-A','x64',"-DDESTDIR=$prefix",'-DCMAKE_BUILD_TYPE=Release')
RunTool cmake @('--build','deps/build','--config','Release','--target','deps','--parallel','4')
$sdk=(Get-ChildItem "${env:ProgramFiles(x86)}\Windows Kits\10\Include" -Directory | Sort-Object Name -Descending | Select-Object -First 1).FullName
RunTool cmake @('-S','.','-B','build','-G',$gen,'-A','x64',"-DWIN10SDK_PATH=$($sdk.Replace('\','/'))",'-DBBL_RELEASE_TO_PUBLIC=1',"-DCMAKE_PREFIX_PATH=$prefix/usr/local","-DCMAKE_INSTALL_PREFIX=$root/stage",'-DCMAKE_BUILD_TYPE=Release')
RunTool cmake @('--build','build','--config','Release','--parallel','4')
RunTool cmd @('/c','scripts\run_gettext.bat')
RunTool cmake @('--build','build','--target','install','--config','Release')
Set-Location creator5
$app=Get-ChildItem ../stage -Recurse -Filter 'flash studio.exe' | Select-Object -First 1
if (!$app) {throw 'No Flash Studio GUI executable in staging directory'}
$relative=$app.FullName.Substring((Resolve-Path ../stage).Path.Length+1)
RunTool "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe" @("/DGui=$relative",'Setup.iss')
