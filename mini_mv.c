#include "mini_lib.h"
int main(int argc, char *argv[]) {
    if (argc < 3) {
        mini_printf("Erreur : il faut une source et une destination\n");
        mini_exit();
    }
    // Change le nom selon le fichier (mini_mv, mini_ln...)
   
    mini_mv(argv[1], argv[2]);
    mini_exit();
    return 0;
}