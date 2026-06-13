#include "mini_lib.h"
#include <unistd.h>
#include <errno.h>
int BUF_SIZE = 1024 ;
char *BUFFER; 
int ind = -1;

void mini_printf(char* msg){
    int octets_ecrits,val;
   int i=0;
    if(ind ==-1){
        
        void *p = mini_calloc(1024,1);
    if(p == (void*) -1)
        return;
    BUFFER = p; 
      ind = 0;
}

    while (msg[i] != '\0')
    {
        BUFFER[ind]=msg[i];
        ind++;
        i++;
        if(ind >= BUF_SIZE || BUFFER[ind-1]=='\n'){
            val =ind;
            octets_ecrits = write(1,BUFFER,val);
              
             if(octets_ecrits != val)
                return ;
              ind =0;
            }
            
    }
   
}

int mini_scanf(char* buffer, int size_buffer){
    int octets_lues;
       octets_lues = read(0,buffer,size_buffer);
       if(octets_lues == -1){
        return -1;}
        if(octets_lues == 0){
        return 0; }
       if(octets_lues < size_buffer){
        buffer[octets_lues]='\0';
        return octets_lues; }
       else{
        buffer[octets_lues -1] = '\0';
        return octets_lues ;
    }

}

int mini_strlen(char* s){
    if(s==NULL)
       return -1;
    int i=0;
    while (s[i] != '\0')
    {
       i++;
    }
    return i;
}

int mini_strcpy(char* s, char *d){
    int i=0;
    if(s==NULL || d ==NULL)
        return -1;
        
    while (s[i] != '\0' )
    {
        d[i]=s[i];
        i++;
    }
    d[i]='\0';
    return i;
}

int mini_strcmp(char* s1, char* s2){
    int i=0;
      if(s1==NULL || s2 ==NULL)
        return -1;
    while (s1[i] != '\0'&& s2[i] != '\0'){
        if(s1[i] != s2[i])
          return -1; 
      i++; }
    if(s1[i] != s2[i])
        return -1;
  return 0;

}

void mini_perror(char * message){ 
    mini_printf(message);
}
void int_to_string(long n, char *buffer) {
    // Cas spécial : si le nombre est 0
    if (n == 0) {
        buffer[0] = '0';
        buffer[1] = '\0';
        return;
    }

    int i = 0;      // Index pour le buffer final
    int j = 0;      // Index pour le buffer temporaire
    char temp[32];  // Stockage temporaire (à l'envers)

    // 1. Extraction des chiffres (on obtient le nombre à l'envers)
    while (n > 0) {
        // On prend le dernier chiffre et on ajoute '0' pour avoir le code ASCII
        temp[j] = (n % 10) + '0'; 
        n = n / 10; // On coupe le dernier chiffre
        j++;
    }

    // 2. On retourne la chaine pour la mettre à l'endroit
    while (j > 0) {
        j--; // On recule dans temp
        buffer[i] = temp[j]; // On copie dans buffer
        i++;
    }
    
    buffer[i] = '\0'; // TRES IMPORTANT : Le caractère de fin de chaine
}