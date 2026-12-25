#!/bin/sh
# Graba los dos videos en salida/: el dibujo (cerca de un minuto) y el realista con Bob (varios minutos).
# Uso: ./video.sh dibujo|realista [proyecto] [cuadros]
set -eu
cd "$(dirname "$0")"; mkdir -p salida
p="${2:-casa}"
case "${1:-dibujo}" in
dibujo)
    ./axo "$p" --video "${3:-420}" 1080 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1080 -r 30 -i - \
        -c:v libx264 -crf 17 -pix_fmt yuv420p -movflags +faststart "salida/$p-dibujo.mp4" ;;
realista)
    d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
    ./axo "$p" --pipe "${3:-84}" > "salida/$p.pipe"
    bob eval -q --size 720x720 --spp 16 --render "$d/f.png" "salida/$p.pipe"
    # Bob hace solo la ida; la vuelta son los mismos cuadros al revés, con pausas en cada extremo.
    ffmpeg -v error -y -framerate 24 -i "$d/f_%04d.png" -filter_complex \
        "format=yuv420p,split[a][b];[b]reverse[r];[a]tpad=start_duration=1:start_mode=clone:stop_duration=1.5:stop_mode=clone[i];[r]tpad=stop_duration=1:stop_mode=clone[v];[i][v]concat=n=2" \
        -c:v libx264 -crf 17 -movflags +faststart "salida/$p-realista.mp4" ;;
*) echo "Uso: ./video.sh dibujo|realista [proyecto] [cuadros]" >&2; exit 2 ;;
esac
