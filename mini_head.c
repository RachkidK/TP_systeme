int main(int argc, char *argv[]) {
    if (argc < 2) {
        
        mini_exit();
    }
    // On passe tout à la fonction pour qu'elle gère les options -n etc.
    mini_head(argc, argv); 
    mini_exit();
    return 0;
}