CC = gcc
CFLAGS = -Wall -Wextra -g

# Tes fichiers de bibliothèque (le moteur)
LIB_SRCS = mini_memory.c mini_string.c mini_io.c
LIB_OBJS = $(LIB_SRCS:.c=.o)

# Tous tes programmes (les commandes)

COMMAND_PROGS = mini_touch mini_cp mini_echo mini_cat mini_head mini_tail \
				mini_grep mini_wc mini_ls mini_chmod mini_ln mini_mkdir \
				mini_mv mini_rm mini_rmdir mini_quickdiff mini_du

# Le programme principal (le shell)
SHELL_PROG = mini_shell

all: $(SHELL_PROG) $(COMMAND_PROGS)

# Règle pour compiler la librairie (les .o)
%.o: %.c mini_lib.h
	$(CC) $(CFLAGS) -c $< -o $@

# Règle pour le Shell
$(SHELL_PROG): mini_shell.o $(LIB_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Règle générique pour toutes les commandes (mini_ls, mini_du, etc.)
# Elle dit : pour créer "mini_truc", il faut "mini_truc.o" et la librairie
$(COMMAND_PROGS): %: %.o $(LIB_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Nettoyage
clean:
	rm -f *.o

fclean: clean
	rm -f $(SHELL_PROG) $(COMMAND_PROGS)

re: fclean all