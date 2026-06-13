#include "mini_lib.h"
int main(int argc, char *argv[]) {
    if (argc < 2) {
        
        mini_exit();
    }
    // Change le nom de la fonction selon le fichier (mini_mkdir, mini_rm...)
  
    mini_rmdir(argv[1]);
    mini_exit();
    return 0;
}