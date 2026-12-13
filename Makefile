NAME = Philosophers

FLAGS = -Wall -Werror -Wextra -g 

CC = gcc

SRCS = $(wildcard Srcs/*.c)

OBJS = $(SRCS:.c=.o)

all : $(OBJS)
	@echo "\033[1;32mCompilation en cour"]
	$(CC) $(FLAGS) -pthread -o $(NAME) Srcs/*.o 
	@sleep 0.5
	@clear
	@echo "\033[1;32mCompilation terminee"]

clean :
	@rm -rf Srcs/*.o
	@rm -rf rm -rf Philosophers.exe

fclean: clean
	@${RM} ${NAME}

re: fclean all

SILENT :
