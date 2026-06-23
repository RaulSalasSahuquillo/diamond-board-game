# Contribuir al Juego del Diamante

¡Gracias por tu interés en contribuir! Aquí tienes algunas pautas.

## Cómo Contribuir

1. **Haz un fork** del repositorio.
2. **Crea una rama** para tu funcionalidad o corrección: `git checkout -b feature/mi-mejora`
3. **Realiza tus cambios** siguiendo los estándares de código descritos abajo.
4. **Comprueba** que las tres versiones compilan sin errores: `make clean && make all`
5. **Haz commit** con un mensaje claro: `git commit -m "feat: añadir nueva validación de movimiento"`
6. **Haz push** y abre un **Pull Request**.

## Estándares de Código

- **Lenguaje**: C (C99 o posterior).
- **Flags del compilador**: Compila siempre con `-Wall -Wextra` para detectar avisos.
- **Indentación**: 2 espacios (sin tabuladores).
- **Comentarios**: Escribe los comentarios en el idioma correspondiente al fichero (`game_en.c` → Inglés, `game_es.c` → Castellano).
- **Nombres de variables**: Usa nombres de variables en el idioma correspondiente al fichero fuente.

## Reportar Problemas

- Usa GitHub Issues con un título y descripción claros.
- Incluye los pasos para reproducir el error.
- Especifica tu sistema operativo y versión del compilador.

## Código de Conducta

Sé respetuoso y constructivo. Cada contribución cuenta.
