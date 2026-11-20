CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g3 -fsanitize=address
TARGET  = my_ls
OBJECTS = my_ls.c

all : $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

clean:
	rm -f $(OBJECTS)

fclean:
	rm -f $(TARGET)

re: fclean all
.PHONY: all clean fclean re