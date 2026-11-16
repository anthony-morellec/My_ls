CC      = gcc
CFLAGS  = -Wall -Wextra -Werror
TARGET  = my_ls
OBJECTS = my_ls.c

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

clean:
	rm -f $(TARGET) $(OBJECTS)