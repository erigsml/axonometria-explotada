# Graba los videos en salida\. Uso: .\video.ps1 dibujo   o   .\video.ps1 realista
# Los dos necesitan ffmpeg; el realista también necesita Bob y tarda varios minutos.
param([ValidateSet('dibujo', 'realista')][string]$cual = 'dibujo', [int]$cuadros = 0)
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$axo = if (Test-Path axo.exe) { '.\axo.exe' } else { '.\windows\axo.exe' }
New-Item -ItemType Directory -Force salida | Out-Null
# cmd pasa los bytes tal cual; PowerShell los convertiría en texto.
if ($cual -eq 'dibujo') {
    if (-not $cuadros) { $cuadros = 420 }
    cmd /c "$axo --video $cuadros 1080 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1080 -r 30 -i - -c:v libx264 -crf 17 -pix_fmt yuv420p -movflags +faststart salida\axo-dibujo.mp4"
} else {
    if (-not $cuadros) { $cuadros = 84 }
    $d = Join-Path $env:TEMP "axo-$([IO.Path]::GetRandomFileName())"
    New-Item -ItemType Directory $d | Out-Null
    try {
        cmd /c "$axo --pipe $cuadros > salida\animada.pipe"
        bob eval -q --size 720x720 --spp 16 --render "$d\f.png" salida\animada.pipe
        if ($LASTEXITCODE -ne 0) { throw 'Bob no pudo renderizar.' }
        # Bob hace solo la ida; la vuelta son los mismos cuadros al revés, con pausas en cada extremo.
        ffmpeg -v error -y -framerate 24 -i "$d\f_%04d.png" -filter_complex "format=yuv420p,split[a][b];[b]reverse[r];[a]tpad=start_duration=1:start_mode=clone:stop_duration=1.5:stop_mode=clone[i];[r]tpad=stop_duration=1:stop_mode=clone[v];[i][v]concat=n=2" -c:v libx264 -crf 17 -movflags +faststart salida\axo-realista.mp4
    } finally { Remove-Item -Recurse -Force $d }
}
if ($LASTEXITCODE -ne 0) { throw 'No se pudo grabar el video.' }
Write-Host "Listo: salida\axo-$cual.mp4"
