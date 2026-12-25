<div align="center">

# Axonometría explotada

### Tu proyecto se desarma, flota y se vuelve a armar.

<img src="docs/realista.gif" width="640" alt="Una casa de dos plantas se desarma por capas, flota y se vuelve a armar">

Tú pones los planos. Claude arma el modelo.<br>
Sin SketchUp, sin Lumion, sin mover una pieza a mano.

[Video realista](docs/axo-realista.mp4) · [Video a tinta](docs/axo-dibujo.mp4) · [Empezar](#empieza-aquí-con-claude)

</div>

## De casa a despiece

| Armada | En el aire | Explotada |
|:---:|:---:|:---:|
| <img src="docs/foto-0.jpg" alt="La casa armada, con piscina y terraza"> | <img src="docs/foto-45.jpg" alt="La cubierta y la planta alta ya se separaron"> | <img src="docs/foto-100.jpg" alt="Todas las capas separadas, con el mobiliario a la vista"> |

Cama por cama, cercha por cercha: son 176 piezas, y cada una sabe a dónde vuela y cuándo.

## La misma casa, a tinta

<div align="center">
<img src="docs/lamina.png" width="760" alt="Lámina en blanco y negro con guías rojas punteadas y diez capas rotuladas, del terreno a la cubierta">

<img src="docs/dibujo.gif" width="460" alt="La casa pierde el color al desarmarse y lo recupera al armarse">
</div>

Isométrica exacta, línea gruesa en la silueta y fina en las aristas, guías rojas y capas rotuladas. Pierde el color al desarmarse y lo recupera al armarse. También se abre en una ventana: la giras con el ratón y la desarmas con la rueda.

## Y funciona con cualquier proyecto

<img src="docs/plantilla.jpg" alt="Un pabellón sencillo armado y explotado, a tinta y realista">

Este pabellón es la plantilla para empezar el tuyo. El encuadre, las sombras y los rótulos se acomodan solos.

## Empieza aquí, con Claude

Necesitas [Claude Code](https://claude.com/claude-code) en Windows o Linux. Ábrelo en una carpeta vacía y pega esto:

```text
Clona https://github.com/erigsml/axonometria-explotada y lee README.md y CLAUDE.md.
Revisa qué me falta instalar para usarlo en esta computadora, explícamelo simple y,
cuando te diga que sí, instálalo. Después compila, corre las pruebas
y enséñame la casa de ejemplo armada y explotada.
```

Cuando funcione, pídele tu proyecto. Adjunta tus planos en PDF o imagen, con cotas:

```text
Quiero la axonometría explotada de este proyecto. Te adjunto las plantas y un corte.
Crea un proyecto nuevo a partir de plantilla.blood, sin tocar la casa de ejemplo.
Antes de modelar, dime qué medidas entendiste y pregúntame las que falten.
Muéstrame primero el dibujo armado y explotado; cuando lo apruebe, haz el video realista.
```

Luego se ajusta conversando: «sube más la cubierta», «que los muros salgan uno por uno», «el piso en concreto pulido», «agrega la escalera como capa aparte».

**Lo que más ayuda:** plantas acotadas de cada nivel, alturas de piso a techo, espesor de losas y muros, tipo de cubierta, y qué capas quieres mostrar. Todavía no abre archivos de SketchUp, Revit, Rhino o AutoCAD: exporta los planos a PDF.

## Qué se usa y para qué

| Herramienta | Qué hace aquí | Windows | Linux |
|---|---|---|---|
| [Blood](https://github.com/anomalyco/blood) | Lenguaje en que están el modelo, la animación y el dibujo en vivo | Experimental | Sí |
| [Bob](https://github.com/Bndrwe/bob) | Render realista: luz, madera, vidrio, concreto | Sí | Sí |
| LLVM y Visual Studio Build Tools | Blood los usa para crear el programa | Sí | Solo Clang |
| SDL2 | Abre la ventana | Se descarga solo | Sí |
| [ffmpeg](https://ffmpeg.org) | Une los cuadros en imágenes y videos | Sí | Sí |

El camino completo:

```text
planos → tu_proyecto.blood → Blood ─┬→ ventana interactiva y video a tinta
                                    └→ script .pipe → Bob → imágenes y video realista
```

El proyecto se describe **una sola vez** y de ahí salen los dos estilos.

## Instalación a mano

Claude hace esto por ti. Aquí está por si lo prefieres así.

### Windows 10 u 11 (64 bits)

En **PowerShell**:

```powershell
winget install Git.Git
winget install LLVM.LLVM
winget install Gyan.FFmpeg
winget install Microsoft.VisualStudio.2022.BuildTools --override "--wait --passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"

# Blood
irm https://raw.githubusercontent.com/anomalyco/blood/HEAD/tools/install/install.ps1 -OutFile "$env:TEMP\instalar-blood.ps1"
powershell -ExecutionPolicy Bypass -File "$env:TEMP\instalar-blood.ps1"

# Bob
irm https://raw.githubusercontent.com/bndrwe/bob/main/tools/install.ps1 | iex
```

Visual Studio Build Tools pesa varios GB. Al terminar, **cierra PowerShell y ábrelo de nuevo**:

```powershell
git clone https://github.com/erigsml/axonometria-explotada
cd axonometria-explotada
powershell -ExecutionPolicy Bypass -File compilar.ps1
.\axo.exe
```

### Linux

```sh
# Ubuntu o Debian
sudo apt install git clang libsdl2-dev libgl1-mesa-dev ffmpeg
# Fedora
sudo dnf install git clang SDL2-devel mesa-libGL-devel ffmpeg-free

curl -fsSLO https://github.com/anomalyco/blood/raw/HEAD/tools/install/install.sh && sh install.sh
curl -fsSL https://raw.githubusercontent.com/bndrwe/bob/main/tools/install.sh | sh
export PATH="$HOME/.blood/bin:$HOME/.local/bin:$PATH"

git clone https://github.com/erigsml/axonometria-explotada
cd axonometria-explotada
blood build --release -o axo
./axo
```

## Usarlo

`axo` abre la casa de ejemplo; `axo plantilla`, el pabellón sencillo; `axo nombre`, tu proyecto.

| Control | Acción |
|---|---|
| Rueda | desarmar y armar a mano |
| Arrastrar con clic | mirar desde otro lado |
| I | volver a la isométrica exacta |
| Espacio | pausar o seguir |
| C | color siempre, o solo cuando está armado |
| F11 / Esc | pantalla completa / salir |

**Videos**, que quedan en la carpeta `salida`:

| | Windows | Linux |
|---|---|---|
| A tinta | `powershell -ExecutionPolicy Bypass -File video.ps1 dibujo plantilla` | `./video.sh dibujo plantilla` |
| Realista (tarda varios minutos) | `powershell -ExecutionPolicy Bypass -File video.ps1 realista plantilla` | `./video.sh realista plantilla` |

**Una imagen realista grande, y el modelo para Blender.** El número va de `0` (armado) a `100` (explotado). En Windows:

```powershell
cmd /c "axo.exe plantilla --pipe-fija 100 > lamina.pipe"
bob eval -q --size 2000x2000 --spp 64 --render lamina.png lamina.pipe
bob eval -q --scene --out lamina.glb lamina.pipe
```

En Linux, la primera línea es `./axo plantilla --pipe-fija 100 > lamina.pipe`.

## Cómo está construido

| Archivo | Qué hace | ¿Lo cambias? |
|---|---|---|
| `plantilla.blood` | pabellón de 6 x 4 m, comentado paso a paso | Cópialo para empezar |
| `casa.blood` | ejemplo completo de dos plantas | Para inspirarte |
| `proyectos.blood` | la lista de proyectos | Agrega el tuyo |
| `piezas.blood` | cajas, muros con vanos, cubiertas, árboles y materiales | Solo para piezas o materiales nuevos |
| `dibujo.blood` | cámara, líneas, sombras, guías y rótulos | Rara vez |
| `bob.blood` | escribe el proyecto para Bob | Rara vez |
| `base.blood`, `main.blood` | tiempos de la animación y opciones | Rara vez |
| `plataforma/`, `shaders/` | ventana y gráficos (C y GLSL) | No |

Un proyecto es una lista de piezas en metros. Cada grupo dice hacia dónde flota y cuándo sale:

```text
// Sube 6 m y sale primero
c.grupo(v3(0.0, 0.0, 6.0), 0.0)
c.caja(-3.4, -2.4, 3.0, 3.4, 2.4, 3.15, TEJA)
c.rotulo("CUBIERTA", v3(3.4, 2.4, 3.1))
```

## Si algo falla

Pégale el error a Claude. Lo más común:

| Problema | Solución |
|---|---|
| No reconoce `blood`, `bob`, `clang` o `ffmpeg` | Cierra la terminal y ábrela de nuevo |
| Falta `SDL2.dll` | Tiene que estar junto a `axo.exe`; `compilar.ps1` lo pone ahí |
| No se pudo abrir la ventana con OpenGL 3.3 | Actualiza el controlador de la tarjeta gráfica |
| Blood no compila en Windows | Allí es experimental. Usa `wsl --install` y sigue los pasos de Linux dentro de Ubuntu |

Cada cambio se compila y se prueba en Windows y en Linux: [resultados](../../actions).

<sub>[MIT](LICENSE) © 2026 Soerig. Hecho con [Blood](https://github.com/anomalyco/blood) y [Bob](https://github.com/Bndrwe/bob).</sub>
