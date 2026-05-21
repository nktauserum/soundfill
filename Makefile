CC = gcc
CFLAGS = -Wall -Wextra -pedantic 
LIBS = -lrt -lasound -ljack -lpthread -lportaudio -lncurses
SRC = soundfill.c noise.c
OBJ = $(SRC:.c=.o)
TARGET = soundfill

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LIBS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
