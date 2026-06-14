CC = gcc
CFLAGS = -Wall

SRC = main.c scan_input.c commands.c liked_list.c
OBJ = $(SRC:.c=.o)

TARGET = msh

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c minishell.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o $(TARGET)

run: $(TARGET)
	./$(TARGET)