# Axonometría explotada: guía para Claude

Base para convertir proyectos de arquitectura en axonometrías isométricas que se desarman y se arman. Quien te lo pide probablemente es arquitecta o arquitecto, no programador: explica sin jerga, haz tú los pasos técnicos y enséñale imágenes, no código. Responde en su idioma.

## Cómo está hecho

Cada proyecto es un archivo que devuelve una lista de piezas (`casa.blood`, `plantilla.blood`) y está anotado en `proyectos.blood`. De esa lista salen el dibujo en vivo (`dibujo.blood`, con OpenGL) y un script `.pipe` (`bob.blood`) que Bob convierte en render realista. `piezas.blood` es la caja de herramientas.

- **Blood** es un lenguaje nuevo y cambia seguido: no adivines la sintaxis. Imita este código y usa `blood guide`, `blood guide language` y `blood guide traps`.
- **Bob** se aprende con `bob spec` (también `bob spec scene`, `materials` y `cli`).

## Preparar la computadora

Los comandos están en `README.md`. Revisa primero qué ya está instalado (`git`, `clang`, `blood`, `bob`, `ffmpeg`) y pide permiso antes de instalar. En Windows:

- Hacen falta LLVM y Visual Studio Build Tools con C++. Avisa que pesan varios GB.
- Lo recién instalado no aparece en el `PATH` de una terminal ya abierta.
- Blood es experimental ahí. Si no logras compilar, propón WSL y sigue los pasos de Linux.

## Hacer un proyecto nuevo

1. **Lee los planos y repite las medidas** que entendiste: plantas, alturas, espesores, cubierta, vanos. Pregunta lo que falte o no se lea; no lo inventes en silencio.
2. **Copia `plantilla.blood`** a `nombre.blood`, cambia el nombre de su función y agrégalo a `proyectos.blood` en los dos lugares: la lista `PROYECTOS` y el `match`. No modifiques los ejemplos.
3. **Modela por capas, de abajo hacia arriba**, y mira el resultado a medida que avanzas.
4. **Muestra** el dibujo armado y explotado, corrige con la persona y solo al final haz el video realista, que tarda varios minutos.

## Las piezas

Metros. `x` a lo largo, `y` al fondo, `z` hacia arriba. Centra la planta en el origen, con el terreno en `z = 0`. Se ven las fachadas `-y` (izquierda) y `+x` (derecha): pon ahí la principal.

| Llamada | Qué hace |
|---|---|
| `c.grupo(va, ini)` | las piezas siguientes flotan `va` metros y salen en `ini` (0 a 0.58) |
| `c.caja(x0, y0, z0, x1, y1, z1, MATERIAL)` | caja entre dos esquinas: losas, vigas, muebles |
| `c.muro(eje, en, desde, hasta, z, alto, [vanos], suelta)` | muro con ventanas y puertas |
| `vano(desde, hasta, abajo, arriba)` | un hueco para `muro` |
| `c.dos_aguas(y, z, sube, corre)` y luego `c.faldon(x, ancho, largo, grueso, sube, lado, MATERIAL)` | cubierta inclinada; `lado` es -1.0 o 1.0 |
| `c.pon(HASTIAL, base, medidas, MATERIAL)` | triángulo bajo la cubierta |
| `c.pon(CILINDRO, centro, v3(r, r, alto), MATERIAL)` | columnas |
| `c.arbol(x, y, r)`, `c.silla(...)`, `c.cama(...)` | ambientación |
| `c.rotulo("TEXTO", punto)` | nombre de la capa y punto que señala |

- **Muros:** `eje` 0 mira a x y corre por y; `eje` 1 mira a y y corre por x. `en` es su centro en el eje al que mira. Miden 20 cm; se cambia con `c.espesor`. `suelta` es cuánto se separan las ventanas; con 0 el muro es interior y no lleva guías. La ventana sale hacia el lado del signo de `en`, así que la planta debe estar centrada.
- **Vanos:** `desde` y `hasta` van en coordenadas del proyecto; las alturas, desde el pie del muro. No pueden tocar los bordes: una puerta empieza en 0.05. Si empieza a menos de 0.1 y mide menos de 1.3 de ancho lleva hoja de madera; si no, ventana.
- **Losas con hueco** (escaleras, patios): mira la de entrepiso en `casa.blood`.
- **Orden:** las capas altas llevan `ini` menor y suben más que las de abajo. Los muros salen hacia su lado. Para el efecto de piezas de Lego, divide pisos y cubiertas en tramos con `ini` apenas distinto (0.01 a 0.02).
- **Guías rojas** verticales: `c.guias.push(Guia { a, va, ini })`, como al final de `casa.blood`.
- **Rótulos:** solo mayúsculas, números, tildes y Ñ. El punto debe caer en una pieza visible y dos rótulos no deben quedar a la misma altura.
- **Materiales:** en `MATERIALES` cada uno tiene su color para el dibujo y su texto para Bob. Si agregas uno, cambia también el tamaño del arreglo.

El encuadre, las sombras y el espacio para los rótulos se calculan solos.

## Compilar y revisar

| | Windows | Linux |
|---|---|---|
| Compilar | `powershell -ExecutionPolicy Bypass -File compilar.ps1` | `blood build --release -o axo` |
| Pruebas | `blood test` | `blood test` |
| Abrir | `.\axo.exe nombre` | `./axo nombre` |
| Videos | `video.ps1 dibujo nombre` o `realista nombre` | `./video.sh dibujo nombre` o `realista nombre` |

Para **mirar** tu trabajo, saca un cuadro y léelo como imagen. El primer número va de 0 (armado) a 100 (explotado); el segundo es el lado en píxeles y se repite en `-s`:

```sh
./axo nombre --foto 100 1000 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1000x1000 -i - salida/cuadro.png
./axo nombre --pipe-fija 100 > salida/lamina.pipe
bob eval -q --size 720x720 --spp 16 --render salida/lamina.png salida/lamina.pipe
```

En Windows pon esas líneas con `|` o `>` dentro de `cmd /c "..."`: PowerShell 5 convierte los bytes en texto y los daña. Crea antes la carpeta `salida`.

Antes de decir que está listo: compila, corre `blood test` y mira cuadros en 0, 25, 50, 75 y 100. Revisa que nada se atraviese, que las medidas coincidan con el plano y que los rótulos se lean.
