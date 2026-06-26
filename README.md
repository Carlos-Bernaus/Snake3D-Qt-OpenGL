# Snake 3D - Interacción y Diseño de Interfaces

Versión en tres dimensiones del clásico juego **Snake** (la serpiente), programada en C++ utilizando **Qt** y **OpenGL** para el renderizado 3D en tiempo real. Este proyecto destaca por integrar transformaciones tridimensionales complejas, gestión de cámaras y un bucle de juego interactivo.

## 🚀 Características del Proyecto
- **Escena Tridimensional**: Representación en 3D de la serpiente articulada (cabeza, segmentos del cuerpo y cola) y de la comida (canica), moviéndose sobre un tablero tridimensional de 30x30 unidades.
- **Sistema de Dos Cámaras**:
  - **Cámara de Perspectiva**: Vista en perspectiva desde un punto de vista subjetivo/aéreo, permitiendo una rotación interactiva alrededor de la escena.
  - **Cámara Ortográfica**: Vista superior bidimensional (tipo minimapa) que se proyecta sobre el tablero completo.
- **Movimiento Articulado**: La serpiente avanza paso a paso de forma realista, donde cada segmento del cuerpo sigue la trayectoria del segmento anterior.
- **Bucle de Juego Temporizado**: Movimiento automatizado regulado por un temporizador (`QTimer`), simulando el flujo de juego clásico de Snake.
- **Interacción con Ratón**: Rotación interactiva de la cámara mediante arrastre con el ratón en la vista de perspectiva.

## 🎮 Controles del Juego
- **Dirección de la Serpiente**: Utiliza las **flechas de dirección (`↑`, `↓`, `←`, `→`)** para cambiar el rumbo de la serpiente sobre el plano XZ. Si el temporizador está desactivado, pulsar una flecha moverá la serpiente manualmente un paso.
- **Cambio de Cámara**: Tecla **`C`** para alternar instantáneamente entre la cámara en perspectiva y la cámara ortográfica superior.
- **Control del Temporizador**: Tecla **`T`** para activar o desactivar el movimiento automático continuo (el tiempo de actualización es de 200 ms).
- **Reinicio del Juego**: Tecla **`R`** para reiniciar la partida (limpia el cuerpo, detiene el temporizador y devuelve la serpiente a la posición de inicio).
- **Control de la Cámara (Ratón)**: En modo perspectiva, haz **clic izquierdo y arrastra** el ratón para rotar la cámara (`psi` y `theta`) y observar la escena desde diferentes ángulos.

## 📂 Estructura del Repositorio
- `Exercici-2-2526Q2.pdf`: Enunciado oficial detallando las especificaciones, reglas de colisión y requerimientos técnicos del juego.
- `escenaInicial.png`, `escenaFinal.png`, `escenaFinal2.png`, `escenaFinal3.png`: Capturas de pantalla que muestran las diferentes fases del juego y los modos de cámara.
- `Exercici-2/`: Carpeta con el código fuente C++, shaders de OpenGL (Vertex/Fragment shaders de GLSL) y los archivos de modelado 3D de la serpiente y la manzana (`.obj` y `.mtl` en la carpeta `models`).

## 🛠️ Compilación y Ejecución
Este proyecto requiere tener instalado **Qt SDK** (compatible con Qt 5 o Qt 6) junto con las bibliotecas de **OpenGL**.

### Desde Qt Creator:
1. Abre Qt Creator y selecciona **Abrir Proyecto**.
2. Elige el archivo `Exercici-2/Exercici-2.pro`.
3. Configura tu Kit y ejecuta el proyecto con `Ctrl+R`.

### Desde Terminal (Linux/macOS):
```bash
cd Exercici-2
qmake Exercici-2.pro
make
./Exercici-2
```
