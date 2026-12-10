# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -Iinclude

# Bibliothèques pour Raylib sous Linux
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Fichiers sources et nom de l'exécutable
SRC = src/main.c src/render.c src/stats.c
OBJ = $(SRC:.c=.o)
TARGET = main

# Règle par défaut
all: $(TARGET)

# Édition de liens
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LIBS)

# Compilation des fichiers objets (.c -> .o)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Règle pour compiler ET lancer le jeu
run: $(TARGET)
	./$(TARGET)

# Nettoyage des fichiers générés
clean:
	rm -f src/*.o $(TARGET)

.PHONY: all run clean
