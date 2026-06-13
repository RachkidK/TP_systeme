#include "mini_lib.h"
int main(int argc, char *argv[]) {
    char *cible;

    // Si pas d'argument, on vise le dossier courant "."
    if (argc < 2) {
        cible = ".";
    } else {
        cible = argv[1];
    }

    // Lancement du calcul
    long resultat = mini_du(cible);

    // Affichage : "TAILLE    CHEMIN"
    char buffer_nb[100];
    int_to_string((int)resultat, buffer_nb); // Cast en int pour ta fonction
    
    mini_printf(buffer_nb);
    mini_printf("\t");
    mini_printf(cible);
    mini_printf("\n");

    mini_exit();
    return 0;
}