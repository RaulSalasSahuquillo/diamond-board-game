#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

// 13 filas y 7 columnas
#define FILAS 13
#define COLUMNAS 7

// Variables globales del juego
int ganado = 0;        // Determina si alguien ha ganado o no
int turno = 0;         // Determina los turnos entre jugador 1 y jugador 2
int direccion;         // Determina la dirección de un movimiento
int cantidad;          // Determina las casillas que se desplaza en un movimiento
int posible = 1;       // Determina si un movimiento es válido
int filas = 12;        // Posición de la ficha en el eje Y
int cols = 3;          // Posición de la ficha en el eje X

char tablero[FILAS][COLUMNAS] = {
    {' ', ' ', ' ', 'A', ' ', ' ', ' '},
    {' ', ' ', 'O', ' ', 'O', ' ', ' '},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {' ', ' ', 'O', ' ', 'O', ' ', ' '},
    {' ', ' ', ' ', 'S', ' ', ' ', ' '}
};

// Función para imprimir el tablero
void imprimirTablero() {
  printf("\n");
  for (int i = 0; i < FILAS; i++) {
    for (int j = 0; j < COLUMNAS; j++) {
      printf("%c", tablero[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  int opcion;
  imprimirTablero();
  printf("Pulsa 1 para jugar con alguien o 2 para jugar contra la máquina:\n");
  scanf("%d", &opcion);

  if (opcion == 1) {
    printf("\nPara mover la ficha debes escribir 2 elementos: una dirección (1: izquierda 2: recto 3: derecha) y un número que corresponderá al número de casillas que se desplazará\n");
    tablero[12][3] = 'X';

    int jugadorActual = 1;
    while (ganado == 0) {
      if (turno % 2 == 0) {
        jugadorActual = 1;
      } else {
        jugadorActual = 2; // Indica cuál de los jugadores juega en ese turno
      }

      imprimirTablero();
      printf("El turno del jugador %d:\n", jugadorActual);
      direccion = 0;
      cantidad = 0;
      scanf("%d %d", &direccion, &cantidad);

      // Validar límites del tablero
      if (cols < 2) {
        if (direccion == 1) {
          if (0 > cols - cantidad) {
            posible = 0;
          }
        }
      }

      if (cols > 4) {
        if (direccion == 3) {
          if (6 < cols + cantidad) {
            posible = 0;
          }
        }
      }

      if (cantidad < 1 || cantidad > 2 || direccion < 1 || direccion > 3) {
        posible = 0;
      }

      // Comprobar si la casilla de destino es válida
      if (direccion == 1) {
        filas = filas - cantidad;
        cols = cols - cantidad;
        if (tablero[filas][cols] == ' ') {
          posible = 0;
          cols = cols + cantidad;
          filas = filas + cantidad;
        } else {
          cols = cols + cantidad;
          filas = filas + cantidad;
        }
      }

      if (direccion == 3) {
        cols = cols + cantidad;
        filas = filas + cantidad;
        if (tablero[filas][cols] == ' ') {
          if (cols != 6) {
            posible = 0;
          }
          cols = cols - cantidad;
          filas = filas - cantidad;
        } else {
          cols = cols - cantidad;
          filas = filas - cantidad;
        }
      }

      if (direccion == 2) {
        cantidad = cantidad * 2;
        filas = filas - cantidad;
        if (tablero[filas][cols] == ' ') {
          posible = 0;
          filas = filas + cantidad;
          cantidad = cantidad / 2;
        } else {
          filas = filas + cantidad;
          cantidad = cantidad / 2;
        }
      }

      // Ejecutar el movimiento si es válido
      if (posible == 1) {
        if (direccion == 1) {
          tablero[filas][cols] = 'O';
          filas = filas - cantidad;
          cols = cols - cantidad;
          tablero[filas][cols] = 'X';
        }

        if (direccion == 3) {
          tablero[filas][cols] = 'O';
          filas = filas - cantidad;
          cols = cols + cantidad;
          tablero[filas][cols] = 'X';
        }

        if (direccion == 2) {
          tablero[filas][cols] = 'O';
          cantidad = cantidad * 2;
          filas = filas - cantidad;
          tablero[filas][cols] = 'X';
        }

        turno++;
        if (tablero[0][3] == 'X') {
          ganado = 1;
        }
      } else {
        printf("Error: movimiento no válido.\n");
        tablero[filas][cols] = 'X';
        posible = 1;
        direccion = 0;
        cantidad = 0;
      }
      posible = 1;
    }
    imprimirTablero();
    printf("\n¡Ha ganado el jugador %d!\n", jugadorActual);

  } else {
    printf("\nPara mover la ficha debes escribir 2 elementos: una dirección (1: izquierda 2: recto 3: derecha) y un número que corresponderá al número de casillas que se desplazará\n");
    tablero[12][3] = 'X';

    while (ganado == 0) {
      imprimirTablero();
      printf("El turno del jugador:\n");
      direccion = 0;
      cantidad = 0;
      scanf("%d %d", &direccion, &cantidad);

      // Validar límites del tablero
      if (cols < 2) {
        if (direccion == 1) {
          if (0 > cols - cantidad) {
            posible = 0;
          }
        }
      }

      if (cols > 4) {
        if (direccion == 3) {
          if (6 < cols + cantidad) {
            posible = 0;
          }
        }
      }

      if (cantidad < 1 || cantidad > 2 || direccion < 1 || direccion > 3) {
        posible = 0;
      }

      // Comprobar si la casilla de destino es válida
      if (direccion == 1) {
        filas = filas - cantidad;
        cols = cols - cantidad;
        if (tablero[filas][cols] == ' ') {
          posible = 0;
          cols = cols + cantidad;
          filas = filas + cantidad;
        } else {
          cols = cols + cantidad;
          filas = filas + cantidad;
        }
      }

      if (direccion == 3) {
        cols = cols + cantidad;
        filas = filas + cantidad;
        if (tablero[filas][cols] == ' ') {
          if (cols != 6) {
            posible = 0;
          }
          cols = cols - cantidad;
          filas = filas - cantidad;
        } else {
          cols = cols - cantidad;
          filas = filas - cantidad;
        }
      }

      if (direccion == 2) {
        cantidad = cantidad * 2;
        filas = filas - cantidad;
        if (tablero[filas][cols] == ' ') {
          posible = 0;
          filas = filas + cantidad;
          cantidad = cantidad / 2;
        } else {
          filas = filas + cantidad;
          cantidad = cantidad / 2;
        }
      }

      // Ejecutar el movimiento del jugador si es válido
      if (posible == 1) {
        if (direccion == 1) {
          tablero[filas][cols] = 'O';
          filas = filas - cantidad;
          cols = cols - cantidad;
          tablero[filas][cols] = 'X';
        }

        if (direccion == 3) {
          tablero[filas][cols] = 'O';
          filas = filas - cantidad;
          cols = cols + cantidad;
          tablero[filas][cols] = 'X';
        }

        if (direccion == 2) {
          tablero[filas][cols] = 'O';
          cantidad = cantidad * 2;
          filas = filas - cantidad;
          tablero[filas][cols] = 'X';
        }
      } else {
        printf("Error: movimiento no válido.\n");
        tablero[filas][cols] = 'X';
        direccion = 0;
        cantidad = 0;
      }

      // Turno de la IA
      if (posible == 1) {
        imprimirTablero();
        printf("El turno de la IA:\n");

        srand(time(NULL));

        // Buscar el mejor movimiento entre las 6 combinaciones posibles
        int mejorDir = -1, mejorCant = -1;
        int mejorPuntuacion = 9999;
        int numMejores = 0;

        for (int d = 1; d <= 3; d++) {
          for (int c = 1; c <= 2; c++) {
            int nf = filas, nc = cols;

            // Calcular la posición de destino
            if (d == 1) {
              nf = filas - c;
              nc = cols - c;
            } else if (d == 2) {
              nf = filas - c * 2;
              nc = cols;
            } else if (d == 3) {
              nf = filas - c;
              nc = cols + c;
            }

            // Validar que esté dentro de los límites del tablero
            if (nf < 0 || nf >= FILAS || nc < 0 || nc >= COLUMNAS) {
              continue;
            }

            // Validar que la casilla de destino sea jugable
            if (tablero[nf][nc] == ' ') {
              continue;
            }

            // Puntuar: distancia a la meta (0,3), menor es mejor
            int puntuacion = nf + abs(nc - 3);

            if (puntuacion < mejorPuntuacion) {
              mejorPuntuacion = puntuacion;
              mejorDir = d;
              mejorCant = c;
              numMejores = 1;
            } else if (puntuacion == mejorPuntuacion) {
              numMejores++;
              // Elegir aleatoriamente entre empates
              if (rand() % numMejores == 0) {
                mejorDir = d;
                mejorCant = c;
              }
            }
          }
        }

        // Ejecutar el movimiento de la IA
        if (mejorDir != -1) {
          tablero[filas][cols] = 'O';
          if (mejorDir == 1) {
            filas = filas - mejorCant;
            cols = cols - mejorCant;
          } else if (mejorDir == 2) {
            filas = filas - mejorCant * 2;
          } else if (mejorDir == 3) {
            filas = filas - mejorCant;
            cols = cols + mejorCant;
          }
          tablero[filas][cols] = 'X';
          printf("La IA mueve: dirección %d, cantidad %d\n", mejorDir, mejorCant);
        } else {
          printf("Error: la IA no puede mover.\n");
        }
        posible = 1;
      }

      // Comprobar si alguien ha ganado
      if (tablero[0][3] == 'X') {
        ganado = 1;
      }
      posible = 1;
    }

    imprimirTablero();
    if (turno % 2 == 0) {
      printf("\n¡Ha ganado el jugador!\n");
    } else {
      printf("\n¡Ha ganado la IA!\n");
    }
  }

  return 0;
}
