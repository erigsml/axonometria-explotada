# Axonometría explotada: guía para Claude

Una casa que se desarma y se arma en axonometría isométrica. La persona que te lo pide probablemente es arquitecta, no programadora: explica sin jerga, haz tú los pasos técnicos y enséñale imágenes, no código. Responde en su idioma.

## Cómo está hecho

`casa.blood` describe la casa una sola vez. De ahí salen el dibujo en vivo (`dibujo.blood` y OpenGL) y un script `.pipe` que Bob convierte en render realista (`bob.blood`). Para otro proyecto casi siempre basta con cambiar `casa.blood`.

- **Blood** es un lenguaje nuevo y cambia seguido: no adivines la sintaxis. Mira cómo lo hace este código y usa `blood guide`, `blood guide language` y `blood guide traps`.
- **Bob** se aprende con `bob spec` (`bob spec scene`, `materials`, `cli`).

## Preparar la computadora

Revisa primero qué hay instalado y pide permiso antes de instalar. Los comandos están en `README.md`. En Windows:

- Ver la casa (`windows\axo.exe`) no necesita nada. Para imágenes realistas basta con Bob; ffmpeg solo hace falta para videos.
- Solo para **cambiar** la casa se necesitan Blood, LLVM y Visual Studio Build Tools.
- Blood es experimental en Windows. Si falla la instalación o la compilación, propón WSL (`wsl --install`) y sigue los pasos de Linux.
- Tras instalar algo, el `PATH` nuevo solo se ve en una terminal nueva.

## Compilar y revisar

| | Windows | Linux |
|---|---|---|
| Compilar | `powershell -ExecutionPolicy Bypass -File compilar.ps1` | `blood build --release -o axo` |
| Pruebas | `blood test` | `blood test` |
| Abrir | `.\axo.exe` | `./axo` |
| Videos | `video.ps1 dibujo` o `realista` | `./video.sh dibujo` o `realista` |

Para **mirar** tu trabajo sin abrir la ventana, saca un cuadro y léelo como imagen. El primer número va de 0 (armada) a 100 (explotada); el segundo es el lado en píxeles y debe coincidir en los dos programas:

```sh
./axo --foto 100 1000 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1000x1000 -i - cuadro.png
./axo --pipe-fija 100 > casa.pipe
bob eval -q --size 720x720 --spp 16 --render realista.png casa.pipe
```

En Windows, pon esas tuberías y redirecciones dentro de `cmd /c "..."`: PowerShell 5 convierte los bytes en texto y daña el resultado.

Antes de decir que algo está listo: compila, corre `blood test` y mira cuadros en 0, 25, 50, 75 y 100. El render realista completo tarda varios minutos; prueba antes con un cuadro.

## Cambiar la casa

Medidas en metros; `x` a lo largo, `y` al fondo, `z` hacia arriba, con el origen en el centro de la planta y el terreno en `z = 0`. La cámara mira desde `+x`, `-y`, arriba: se ven las fachadas `-y` (izquierda) y `+x` (derecha).

1. **Pide medidas:** planta de cada piso, alturas, espesor de losas, tipo de cubierta, vanos. Si te dan un plano en PDF o imagen, léelo y confirma con la persona las cotas dudosas. No las inventes en silencio.
2. **Construye por capas, de abajo hacia arriba.** `c.grupo(va, ini)` fija hacia dónde flotan las piezas siguientes y cuándo salen.
3. **Las capas altas salen antes** (`ini` menor) y suben más. `ini` va de 0 a 0.58. Así ninguna pieza atraviesa a otra; revísalo en los cuadros intermedios.
4. **Muros:** `c.muro(eje, en, desde, hasta, z, alto, vanos, suelta)`. `eje` 0 mira a x y corre por y; `eje` 1 mira a y y corre por x. En `vano(desde, hasta, abajo, arriba)` las dos primeras medidas están en las coordenadas de la casa y las alturas se cuentan desde el pie del muro. Un vano debe quedar dentro del muro, sin tocar sus bordes: una puerta empieza en 0.05. Uno que empieza a menos de 0.1 y mide menos de 1.3 de ancho lleva puerta de madera; los demás llevan ventana.
5. **Cubierta:** `faldon` y las cerchas usan medidas fijas de esta casa (cumbrera en `z = 7.6`, `PENDIENTE`). Ajústalas si cambian el ancho o la altura. Para una cubierta plana usa `caja`.
6. **Rótulos:** el punto debe caer sobre una pieza visible, y dos rótulos no deben pisarse.
7. **Encuadre:** si la casa es mucho más grande, más alta o sube más, cambia en `dibujo.blood` los valores de `Lamina.arma` (`medio`, el centro y el tamaño del mapa de sombra) y en `bob.blood` el centro de la cámara (`_z`).

La letra del dibujo solo tiene mayúsculas, números, tildes y Ñ.

El `.exe` de `windows/` no se actualiza al compilar: el nuevo queda en la carpeta principal.
