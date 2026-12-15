CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
CPPFLAGS = -Iheaders

TARGET = bin/parcialfiltrarproductos

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

SOURCES = 	$(SRC_DIR)/main.c \
			$(SRC_DIR)/productos.c \
			$(SRC_DIR)/lista.c \
			$(SRC_DIR)/fecha.c \
			$(SRC_DIR)/utilitarias.c

OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all clean