int main(int argc, char *argv[]) {
    if (argc < 3) {
        
        mini_exit();
    }
    mini_grep(argv[1], argv[2]);
    mini_exit();
    return 0;
}