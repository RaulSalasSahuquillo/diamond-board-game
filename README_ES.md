# /usr/bin/diamante -> Juego del Diamante

> "Inicializando motor del juego..."
> [OK] Matriz del tablero cargada (13x7).
> [OK] Validación de movimientos activa.
> [OK] Listo para jugar.

🌐 **[English](README.md)**

Un juego de tablero en terminal escrito en C. El jugador debe navegar una ficha ('X') desde la parte inferior de un tablero en forma de diamante hasta la parte superior, moviéndose en diagonal o en línea recta a través de celdas válidas.

Soporta dos modos de juego: **Jugador vs Jugador** y **Jugador vs IA**.

### /var/log/origen

Este proyecto nace de un problema de las pruebas **Jump Math** de Cataluña. Quise descifrar la lógica detrás del juego programando un ordenador para que compitiera contra mí, y así analizar las estrategias ganadoras a través del código.

---

## /usr/bin/caracteristicas

* **Tablero en Forma de Diamante:** Una cuadrícula de 13 filas × 7 columnas donde las celdas válidas forman un patrón de diamante.
* **Tres Direcciones de Movimiento:** Diagonal-izquierda (1), recto-arriba (2) y diagonal-derecha (3), con 1 o 2 casillas por movimiento.
* **Dos Modos de Juego:** Juega contra otro humano o desafía a una IA básica.
* **Validación de Entrada:** Comprobación de límites y validación de celdas para prevenir movimientos ilegales.
* **Código Fuente Multilingüe:** Disponible en inglés y castellano — con nombres de variables, comentarios y textos de interfaz traducidos.

---

## /etc/arquitectura

El flujo del juego funciona de la siguiente manera:

```mermaid
graph TD
    subgraph Bucle del Juego
        Inicio([Inicio]) -->|Imprimir Tablero| Tablero[Mostrar Tablero]
        Tablero -->|Leer Entrada| Entrada["Entrada del Jugador: dirección + cantidad"]
        Entrada -->|Validar| Comprobar{Movimiento válido?}
        Comprobar -->|Sí| Mover[Ejecutar Movimiento]
        Comprobar -->|No| Error[Mostrar Error]
        Error -->|Reintentar| Tablero
        Mover -->|Comprobar Victoria| Victoria{Llegó arriba?}
        Victoria -->|No| Tablero
        Victoria -->|Sí| Fin([Fin del Juego])
    end

    subgraph Modo IA
        Mover -->|Turno IA| IA[La IA Calcula Movimiento]
        IA -->|Ejecutar| Tablero
    end
```

---

## /home/usuario/juego-del-diamante/estructura

```text
.
├── .gitignore               # Ficheros excluidos del control de versiones
├── Makefile                 # Automatización de compilación y ejecución
├── README.md                # Documentación (English)
├── README_ES.md             # Documentación (Castellano)
├── CONTRIBUTING.md          # Guía de contribución (English)
├── CONTRIBUTING_ES.md       # Guía de contribución (Castellano)
└── src/
    ├── game_en.c            # Código fuente (English)
    └── game_es.c            # Código fuente (Castellano)
```

| Fichero / Carpeta | Lenguaje | Descripción |
| :--- | :--- | :--- |
| `Makefile` | Make | Script de automatización para compilar, ejecutar y limpiar todas las versiones. |
| `src/game_en.c` | C | Versión inglesa — variables, comentarios e interfaz en inglés. |
| `src/game_es.c` | C | Versión castellana — variables, comentarios e interfaz en castellano. |
| `CONTRIBUTING.md` | Markdown | Guía de contribución para desarrolladores (English). |
| `.gitignore` | Text | Ignora binarios compilados, ficheros objeto y configuraciones de IDE. |

---

## /usr/bin/instalar

Se proporciona un Makefile para automatizar la compilación y ejecución.

### 1. Compilar Todas las Versiones
```bash
make
```

> [!NOTE]
> El compilador optimiza los binarios con el flag `-O2` y activa todos los avisos (`-Wall -Wextra`) para asegurar la calidad del código.

### 2. Compilar una Sola Versión
```bash
make game_en    # Inglés
make game_es    # Castellano
```

### 3. Ejecutar
```bash
make run-en     # Ejecutar versión inglesa
make run-es     # Ejecutar versión castellana
```

### 4. Limpiar
Para eliminar todos los binarios compilados:
```bash
make clean
```

---

## /var/log/especificaciones

### Distribución del Tablero
El tablero es una matriz de 13×7 que forma un rombo. Las celdas válidas se marcan con `O`, la posición de inicio con `S` (abajo) y la meta con `A` (arriba):

```
   A
  O O
 O O O
O O O O
 O O O
O O O O
 O O O
O O O O
 O O O
O O O O
 O O O
  O O
   S
```

### Sistema de Movimiento
El jugador introduce dos valores en cada turno:
1. **Dirección**: `1` (diagonal-izquierda ↖), `2` (recto ↑), `3` (diagonal-derecha ↗)
2. **Cantidad**: `1` o `2` casillas

El cálculo interno de movimiento:

| Dirección | Cambio en Fila | Cambio en Columna |
| :--- | :--- | :--- |
| 1 (Izquierda) | `fila - cantidad` | `columna - cantidad` |
| 2 (Recto) | `fila - (cantidad × 2)` | Sin cambio |
| 3 (Derecha) | `fila - cantidad` | `columna + cantidad` |

### Condición de Victoria
El juego termina cuando la ficha `X` alcanza la posición `tablero[0][3]` (la celda `A` en la cima del diamante).

---