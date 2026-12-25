# Axo

Una casa que se desarma y se arma en axonometría isométrica, escrita en [Blood](https://github.com/anomalyco/blood) con una capa fina de C para OpenGL.

```sh
blood build --release -o axo
./axo                  # ventana interactiva
./video.sh dibujo      # salida/axo-dibujo.mp4
./video.sh realista    # salida/axo-realista.mp4, con Bob
```

| Control | Acción |
|---|---|
| Espacio | pausar o seguir |
| Rueda | desarmar y armar a mano |
| Arrastrar | mirar desde otro lado |
| I | volver a la isométrica exacta |
| C | color siempre, o solo cuando está armada |

La casa está en `casa.blood`: cada pieza tiene medidas en metros, material, dirección en la que flota y momento en que sale. El dibujo en vivo y el render de Bob salen de ahí.
