# Compila axo.exe en Windows. La primera vez descarga SDL2, la biblioteca que abre la ventana.
# Necesita Blood, LLVM y Visual Studio Build Tools: los pasos están en README.md.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$v = '2.32.10'
if (-not (Test-Path terceros\lib\SDL2.lib)) {
    [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
    $zip = Join-Path $env:TEMP "SDL2-devel-$v-VC.zip"; $tmp = Join-Path $env:TEMP "SDL2-axo"
    Invoke-WebRequest -UseBasicParsing "https://github.com/libsdl-org/SDL/releases/download/release-$v/SDL2-devel-$v-VC.zip" -OutFile $zip
    Expand-Archive -Force $zip $tmp
    New-Item -ItemType Directory -Force terceros\include\SDL2, terceros\lib | Out-Null
    Copy-Item "$tmp\SDL2-$v\include\*" terceros\include\SDL2 -Recurse -Force
    Copy-Item "$tmp\SDL2-$v\lib\x64\SDL2.*" terceros\lib -Force
}
Copy-Item terceros\lib\SDL2.dll . -Force
blood build --release -o axo.exe
if ($LASTEXITCODE -ne 0) { throw 'Blood no pudo compilar. Revisa el error de arriba.' }
Write-Host 'Listo: .\axo.exe'
