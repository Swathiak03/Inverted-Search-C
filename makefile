
CC = gcc
CFLAGS = -Wall -Wextra

SRC = main.c validation.c create_database.c upload_to_hashtable.c \
      display_database.c search.c save_database.c update_database.c \
      free_database.c

TARGET = inverted.exe

all: $(TARGET)

$(TARGET): $(SRC) main.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o