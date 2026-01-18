CC = cc
CFLAGS = -Wall -Wextra -std=c11
TARGET = Text_editor.exe
SRC = Text_editor.c
OBJ = $(SRC:.c=.o)
all: $(TARGET)
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
clean:
	rm -f $(TARGET) $(OBJ)
run: $(TARGET)
	./$(TARGET)
rebuild: clean all
.PHONY: all clean run rebuild