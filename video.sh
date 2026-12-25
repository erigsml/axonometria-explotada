#!/bin/sh
# Graba los dos videos en salida/: el dibujo (segundos) y el realista con Bob (varios minutos).
# Uso: ./video.sh dibujo | realista
set -eu
cd "$(dirname "$0")"; mkdir -p salida
case "${1:-dibujo}" in
dibujo)
    ./axo --video 420 1080 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1080 -r 30 -i - \
        -c:v libx264 -crf 17 -pix_fmt yuv420p -movflags +faststart salida/axo-dibujo.mp4 ;;
realista)
    d="${2:-}"   # carpeta con cuadros ya renderizados, si los hay
    if [ -z "$d" ]; then
        d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
        ./axo --pipe 84 > salida/animada.pipe
        bob eval -q --size 720x720 --spp 16 --render "$d/f.png" salida/animada.pipe
    fi
    # Bob hace solo la ida; la vuelta son los mismos cuadros al revés, con pausas en cada extremo.
    ffmpeg -v error -y -framerate 24 -i "$d/f_%04d.png" -filter_complex \
        "format=yuv420p,split[a][b];[b]reverse[r];[a]tpad=start_duration=1:start_mode=clone:stop_duration=1.5:stop_mode=clone[i];[r]tpad=stop_duration=1:stop_mode=clone[v];[i][v]concat=n=2" \
        -c:v libx264 -crf 17 -movflags +faststart salida/axo-realista.mp4 ;;
*) echo "Uso: ./video.sh dibujo | realista" >&2; exit 2 ;;
esac
