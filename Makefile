# Diamond Board Game — Makefile
# Compiles two language versions of the game:
#   - game_es  (Castellano)
#   - game_en  (English)

CC      = gcc
CFLAGS  = -Wall -Wextra -O2
SRCDIR  = src

# Binary names
BIN_ES  = game_es
BIN_EN  = game_en

# Default: compile all
all: $(BIN_ES) $(BIN_EN)
	@echo ""
	@echo "[OK] All versions compiled successfully."
	@echo "     Run with: make run-es | make run-en"

# Individual targets
$(BIN_ES): $(SRCDIR)/game_es.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "[OK] Compiled: $@"

$(BIN_EN): $(SRCDIR)/game_en.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "[OK] Compiled: $@"

# Run targets
run-es: $(BIN_ES)
	@echo ">> Running Spanish version..."
	@./$(BIN_ES)

run-en: $(BIN_EN)
	@echo ">> Running English version..."
	@./$(BIN_EN)

# Clean
clean:
	rm -f $(BIN_ES) $(BIN_EN)
	@echo "[OK] Cleaned all binaries."

# Phony targets
.PHONY: all clean run-es run-en
