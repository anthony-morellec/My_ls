CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g3 -fsanitize=address
TARGET  = my_ls
OBJECTS = my_ls.c
FUNCTIONS = -o ls_functions ls_functions.c -o my_functions my_functions.c

all : fclean $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(FUNCTIONS) -o $(TARGET) $(OBJECTS)

clean:
	rm -f $(OBJECTS)

fclean:
	rm -f $(TARGET)

re: fclean all
.PHONY: all clean fclean re