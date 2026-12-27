[CmdletBinding()]
param(
    [ValidateSet('Debug', 'Release')][string]$Configuration = 'Release',
    [switch]$Test
)
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$vswhere = Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio/Installer/vswhere.exe'
if (!(Test-Path -LiteralPath $vswhere)) { throw 'Install Visual Studio 2026 with Desktop development with C++.' }
$msbuild = & $vswhere -latest -products '*' -version '[18.0,19.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find 'MSBuild\Current\Bin\MSBuild.exe' | Select-Object -First 1
if (!$msbuild) { throw 'MSBuild and the Visual Studio 2026 x64 C++ toolchain are required.' }
& $msbuild (Join-Path $root 'Octagon.sln') /nologo /m /verbosity:minimal /p:Platform=x64 "/p:Configuration=$Configuration"
if ($LASTEXITCODE) { throw 'MSBuild failed.' }
$app = Join-Path $root "bin\$Configuration\Octagon.exe"
Write-Host "Application  $app"
if ($Test) {
    # random clicks, drags and keys without a window
    foreach ($seed in 3, 5, 7, 11) {
        $process = Start-Process -FilePath $app -ArgumentList '--selftest', '3000', '--seed', $seed -WindowStyle Hidden -Wait -PassThru
        if ($process.ExitCode) { throw "Self test with seed $seed failed with exit code $($process.ExitCode)" }
    }
    Write-Host 'Self tests passed.'
}
