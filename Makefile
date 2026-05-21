CC = gcc
CFLAGS = -Wall -Wextra -pedantic 
LIBS = -lrt -lasound -ljack -lpthread -lportaudio
SRC = noise.c
OBJ = $(SRC:.c=.o)
TARGET = noise

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LIBS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(LIBS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
