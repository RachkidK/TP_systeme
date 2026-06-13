#include "mini_lib.h"
int main(int argc, char *argv[]) {
    (void)argc; // Pour éviter le warning
    mini_echo(argv); 
    mini_exit();
    return 0;
}