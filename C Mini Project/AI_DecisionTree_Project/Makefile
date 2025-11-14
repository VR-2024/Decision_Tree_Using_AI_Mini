CC=gcc
CFLAGS=-Iinclude -Wall
SRC=src/main.c src/decision_tree.c src/evaluator.c src/utils.c
OBJ=$(SRC:.c=.o)

all: decision_tree_ai

decision_tree_ai: $(OBJ)
$(CC) $(OBJ) -o build/decision_tree_ai

clean:
del src\*.o
del build\decision_tree_ai.exe

run:
.\build\decision_tree_ai.exe
