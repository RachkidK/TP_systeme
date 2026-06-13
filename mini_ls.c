#include "mini_lib.h"
int main(int argc, char *argv[]) {
    
    // Si l'utilisateur a écrit "./mini_ls un_dossier"
    if (argc > 1) {
        mini_ls(argv[1]); // On démarre le moteur sur "un_dossier"
    } 
    // Si l'utilisateur a juste écrit "./mini_ls"
    else {
        mini_ls(".");     // On démarre le moteur sur le dossier courant
    }

    mini_exit();
    return 0;
}