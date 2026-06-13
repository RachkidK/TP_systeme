
#include "mini_lib.h"
#include <unistd.h>

extern char *BUFFER; 
extern int ind ;
malloc_element *malloc_list = NULL; //vrai liste
extern flush_list *list;
void* mini_calloc (int size_element, int number_element){
    int x = size_element*number_element;
    if(x > 0){
        int i;
     malloc_element *temp = malloc_list;
     while (temp!= NULL){
      if(temp->statut == 0 && temp->taille >= x){
        temp->statut = 1;
        char* p1;
        p1=temp->ptr;
        for(i=0;i<x;i++)
      p1[i] = 0;
      return temp->ptr;
        
      }
    temp=temp->next; 
    }

        void *p;
    p = sbrk(x);
    if(p == (void*) -1){
    return (void*) -1 ; }
    char* p1;
    p1 = p;
     for(i=0;i<x;i++){
      p1[i] = 0;
     }
     void *A= sbrk(sizeof(malloc_element));
    malloc_element *l1 = A;
    l1->taille=x;
    l1->statut = 1;
    l1->ptr = p;
    l1->next = NULL;
    if(malloc_list==NULL)
    malloc_list = l1;
    else{
        malloc_element *temp = malloc_list;
        while (temp->next != NULL)
        temp=temp->next;
       temp->next = l1;
        
    }
     
  return p;
     
    }

else{
   
   return ((void*) -1);
}

}

void mini_free(void* ptr) {
    
    malloc_element *temp = malloc_list;
    int found = 0; 

    if (temp == NULL) {
        write(1, "liste vide\n", 11);
        return;
    }

    if (temp->ptr == ptr) {
        temp->statut = 0;
        found = 1;
    } else {
        while (temp->ptr != ptr && temp->next != NULL)
            temp = temp->next;
        
        if (temp->ptr == ptr) {
            temp->statut = 0;
            found = 1;
        } else {
            write(1, "ptr introuvable \n", 16);
            return; // Si on trouve pas, on s'arrête là
        }
    }

    if (found) {
        malloc_element *curr = malloc_list;
        
        while (curr != NULL && curr->next != NULL) {
            
            if (curr->statut == 0 && curr->next->statut == 0) {
                
                
                curr->taille = curr->taille + curr->next->taille + sizeof(malloc_element);
                
                
                curr->next = curr->next->next;
                
               
            } else {
                
                curr = curr->next;
            }
        }
    }
}
int free_memory() {
    malloc_element *curr = malloc_list;
    int total_taille = 0;
    
    // On parcourt toute la liste
    while (curr != NULL) {
        // Si le bloc est libre (statut 0)
        if (curr->statut == 0) {
            total_taille += curr->taille;
        }
        curr = curr->next;
    }
    return total_taille; // On retourne l'entier
}
void mini_exit(){
    int octets_ecrits,octets,total=0;
    if(ind > 0){
        octets = ind;
    do{
    
        octets_ecrits = write(1,BUFFER+total,octets);
         total+=octets_ecrits;
         octets = ind-total;
    }while (total < ind);
    }
    flush_list *temp = list;
    while (temp !=NULL)
    {
        mini_fflush(temp->F);
        temp = temp->next;
    }
    
    _exit(0);

}

