CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
CPPFLAGS = -Iheaders

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

TARGET_A = $(BIN_DIR)/item-a
TARGET_B = $(BIN_DIR)/item-b

SOURCES_A = $(SRC_DIR)/lista.c \
            $(SRC_DIR)/nodo_simple.c \
            $(SRC_DIR)/itema.c

SOURCES_B = $(SRC_DIR)/abb.c \
            $(SRC_DIR)/itemb.c \
            $(SRC_DIR)/producto.c

OBJECTS_A = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES_A))
OBJECTS_B = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES_B))

all: item-a item-b

item-a: $(TARGET_A)

item-b: $(TARGET_B)

$(TARGET_A): $(OBJECTS_A) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS_A) -o $@ $(LDLIBS)

$(TARGET_B): $(OBJECTS_B) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS_B) -o $@ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all item-a item-b clean