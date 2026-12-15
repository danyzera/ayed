CC       := gcc
CFLAGS   := -Wall -Wextra -std=c11
CPPFLAGS := -Iinclude
LDFLAGS  :=
LDLIBS   :=

SRC_DIR  := src
OBJ_DIR  := obj
BIN_DIR  := bin

COMMON_SRC := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/parentesis.c

CIRCULAR_SRC := $(SRC_DIR)/pila/pilacircular.c
DINAMICA_SRC := $(SRC_DIR)/pila/piladinamica.c

CIRCULAR_OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/circular/%.o,$(COMMON_SRC) $(CIRCULAR_SRC))
DINAMICA_OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/dinamica/%.o,$(COMMON_SRC) $(DINAMICA_SRC))

CIRCULAR_BIN := $(BIN_DIR)/pila_circular
DINAMICA_BIN := $(BIN_DIR)/pila_dinamica

.PHONY: circular dinamica clean

circular: $(CIRCULAR_BIN)

dinamica: $(DINAMICA_BIN)

$(CIRCULAR_BIN): $(CIRCULAR_OBJ)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(DINAMICA_BIN): $(DINAMICA_OBJ)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ_DIR)/circular/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/dinamica/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(CIRCULAR_OBJ:.o=.d)
-include $(DINAMICA_OBJ:.o=.d)

# Cleanup
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
