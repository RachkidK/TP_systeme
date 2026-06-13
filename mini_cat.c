#include "mini_lib.h"
int main(int argc, char *argv[]) {
    if (argc < 2) {
        mini_printf("Erreur : fichier manquant\n");
        mini_exit();
    }
    for (int i = 1; i < argc; i++) {
        mini_cat(argv[i]);
    }
    mini_exit();
    return 0;
}