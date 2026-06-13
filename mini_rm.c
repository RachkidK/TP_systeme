#include "mini_lib.h"
int main(int argc, char *argv[]) {
    if (argc < 2) {
        mini_printf("Erreur : argument manquant\n");
        mini_exit();
    }
    // Change le nom de la fonction selon le fichier (mini_mkdir, mini_rm...)
    
    mini_rm(argv[1]);
    mini_exit();
    return 0;
}