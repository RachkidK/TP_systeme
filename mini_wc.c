int main(int argc, char *argv[]) {
    if (argc < 2) {
       
        mini_exit();
    }
    // On passe tout à la fonction (elle doit gérer les options si tu en as fait)
    mini_wc(argc, argv); 
    mini_exit();
    return 0;
}