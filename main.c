#include "mini_lib.h"
#include <unistd.h>


extern malloc_element *malloc_list;

int main(){

    // --- PARTIE 1 : Tests Mémoire & Scanf ---
    /*
    char* buffer; 
    void *s;
    s = mini_calloc(7,1);
    buffer = s;
    mini_scanf(buffer,7);
    */

    // --- PARTIE 2 : Tests Lecture/Ecriture manuelle  ---
    /*
    char buff[] = "real madrid";
    MYFILE *F;
    char mode = 'r';
    F = mini_fopen("text.txt", mode);

    MYFILE *P;
    char mode2 = 'w';
    P = mini_fopen("text2", mode2);

     Test mini_fread / mini_fwrite
     mini_fread(buff,2,2,F);
     mini_fwrite(buff,5,2,P);
     mini_fflush(P);
    
     Test copie caractère par caractère
    int c; 
    while ((c = mini_fgetc(F)) != -1 ) {
       mini_fputc(P,c);
    }
    */

    // --- PARTIE 3 : Test de mini_cp ---
    /*
    char *sources = "text.txt";
    char *dest = "copie_text";
    
    
    mini_cp(sources, dest);
   */
   // --------- test de mini_echo------
   /*char *chaine = "bonjour moussa tu vas bien ";
   mini_echo(chaine);  
   */
   // ------ test de mini_cat -------
   /*
   char *src = "text.txt";
   mini_cat(src);
   */
   
   // ------- test mini_head------
   /*char *src = "text.txt";
   mini_head(src,2);
   */
   
   //-------- test mini_tail-------
   /*char *src = "text.txt"
   mini_tail(src,0);
   */

   //------------ test mini_grep-------
   /*char *src = "text.txt";
   mini_grep("paix",src);
   */
   //------------- test mini wc -----------
     /*char *src = "text.txt";
     int i = wc(src);
     */

     
   //-------------- Test de  ls -l ----------
     /*
     mini_ls("/home/nouhou-soumana-abdoul-rahid/INSA/prog_sys");
     */

     //------------ Test de mini_chmod----------
     /*
     mini_chmod("test2.txt", "644");
     mini_ls(".");
     */

     //---------- test de mini_ln-------
     /*
    char * src = "text.txt";
    mini_ln(src,"mon lien");
    mini_ls(".");
    */
    //----------- test de mini_quickdiff-----
    /*char *src = "copie_text";
     char *des = "text2.txt";
      mini_quickdiff(src,des);
    */
   
    // ------- test de mkdir-------
    /*mini_mkdir("rachid");
    */
   /*mini_mv("rachid","nouhou");
   */
   // ------------ test mini_rm-------------
   /*
     mini_rm("test");
   */

   // ---------- test mini_rmdir----
   /*
   mini_rmdir("nouhou");
   */

   mini_shell();
   mini_exit();
   }