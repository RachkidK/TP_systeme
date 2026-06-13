#include "mini_lib.h"
int main(int argc, char *argv[]) {
    if (argc < 3) {
       
        mini_exit();
    }
    mini_cp(argc, argv); // ou mini_cp(argv[1], argv[2]) selon comment tu l'as codé
    mini_exit();
    return 0;
}