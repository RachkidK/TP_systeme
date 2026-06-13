#include "mini_lib.h"
int main(int argc, char *argv[]) {
    if (argc < 3) {
      
        mini_exit();
    }
    mini_quickdiff(argv[1], argv[2]); 
    mini_exit();
    return 0;
}