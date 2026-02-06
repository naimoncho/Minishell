# Nombres y configuraciones
NAME = minishell
CC = gcc
CFLAGS = -Wall -Wextra -Werror #-fsanitize=address #-DDEBUG_TOKENS
INCLUDES = -I. -Ilibft -Iinc -I/usr/local/opt/readline/include
LDFLAGS = -L/usr/local/opt/readline -lreadline -L$(LIBFT_DIR) -lft

# Directorios
LIBFT_DIR = inc/libft
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = inc

# Archivos fuente
SRCS = $(shell find $(SRC_DIR) -type f -name '*.c')
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# Libft
LIBFT = $(LIBFT_DIR)/libft.a

# Colores
GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
RESET = \033[0m

# Reglas principales
all: $(LIBFT) $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@echo "$(BLUE)Enlazando $(NAME)...$(RESET)"
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)
	@echo "$(GREEN)$(NAME) compilado correctamente$(RESET)"

# Regla para objetos
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compilar libft
$(LIBFT):
	@echo "$(BLUE)Compilando libft...$(RESET)"
	$(MAKE) -C $(LIBFT_DIR)

# Regla para testing
test: $(LIBFT)
	@echo "$(BLUE)Compilando tests...$(RESET)"
	$(CC) $(CFLAGS) $(INCLUDES) test_main.c $(LDFLAGS) -o test_split
	@echo "$(GREEN)Ejecutando tests...$(RESET)"
	./test_split

# Limpieza
clean:
	@echo "$(RED)Limpiando objetos...$(RESET)"
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	@echo "$(RED)Limpiando ejecutables...$(RESET)"
	rm -f $(NAME) test_split
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re test