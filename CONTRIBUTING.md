# Contributing to Diamond Board Game

Thank you for your interest in contributing! Here are some guidelines.

## How to Contribute

1. **Fork** the repository.
2. **Create a branch** for your feature or fix: `git checkout -b feature/my-improvement`
3. **Make your changes** following the coding standards below.
4. **Test** that all three versions compile without errors: `make clean && make all`
5. **Commit** with a clear message: `git commit -m "feat: add new movement validation"`
6. **Push** and open a **Pull Request**.

## Coding Standards

- **Language**: C (C99 or later).
- **Compiler flags**: Always compile with `-Wall -Wextra` to catch warnings.
- **Indentation**: 2 spaces (no tabs).
- **Comments**: Write comments in the language corresponding to the file (`game_en.c` → English, `game_es.c` → Spanish).
- **Variable naming**: Use variable names in the corresponding language of the source file.

## Reporting Issues

- Use GitHub Issues with a clear title and description.
- Include steps to reproduce the bug.
- Specify your operating system and compiler version.

## Code of Conduct

Be respectful and constructive. Every contribution matters.
