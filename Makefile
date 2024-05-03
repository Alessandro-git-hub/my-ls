CFLAGS = -Wall -Werror -Wextra
TARGET = my_ls
OBJ = $(SRC: .c = .o)
SRC = my_ls.c directory_input_handling.c directory_node_ops.c text_manipulation.c

all : $(TARGET)

$(TARGET) : $(OBJ)
	gcc $(CFLAGS) -o $(TARGET) $(OBJ) 

clean:
	rm -f *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all