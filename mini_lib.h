#ifndef MINI_LIB_H
#define MINI_LIB_H

void* mini_calloc (int size_element, int number_element);
typedef struct malloc_element{
   
   void*ptr ;
    int taille;
    int statut ;
    struct malloc_element *next;


}malloc_element;

void mini_free(void* ptr);
void mini_exit();
void mini_printf(char* msg);
int mini_scanf(char* buffer, int size_buffer);
int mini_strlen(char* s);
int mini_strcpy(char* s, char *d);
int mini_strcmp(char* s1, char* s2);
void mini_perror(char * message);

typedef struct MYFILE
{
    int fd;
    void * buffer_read;
    void * buffer_write;
    int ind_read;
    int ind_write;

}MYFILE;

MYFILE* mini_fopen(char* file, char mode);
int mini_fread(void* buffer,int size_element, int number_element, MYFILE* file);
int mini_fwrite(void* buffer,int size_element, int number_element, MYFILE* file);
int mini_fflush(MYFILE* file);

typedef struct flush_list{
    MYFILE *F;
    struct flush_list *next;
}flush_list;


void int_to_string(long n, char *buffer);


int mini_fclose(MYFILE* file);
int mini_fgetc(MYFILE* file);
int mini_fputc(MYFILE* file, char c);
int mini_touch(char *file);
int mini_cp(char *src, char *dest);
int mini_echo (char *chaine);
int mini_cat(char *file);
int mini_head(char *file, int n);
int mini_tail(char *file, int n);
int mini_clean(char *file);
int mini_grep(char *text, char *file);
int mini_wc(char* file);
int mini_ls(char *path);
int mini_cp1(char *src,char *des);
int mini_ln(char *src, char *dest);
int mini_quickdiff(char *src, char *dest);
int mini_mkdir(char *path);
int mini_mv(char *src, char *dest);
int mini_rm(char* file);
int mini_rmdir(char *path);
int mini_cd(char *path);
int mini_env(void);
char *mini_getenv(char *name);
int mini_export(char *string);
int mini_shell();
void traiter_commande(char *buffer);
void mini_load_profile();
int mini_export(char *string);


typedef struct linux_dirent {
    unsigned long  d_ino;
    unsigned long  d_off;
    unsigned short d_reclen;
    char           d_name[];
}linux_dirent;

int mini_chmod(char *filename, char *mode_str);
int free_memory();
int free_buffer();
long mini_du(char *chemin);
#endif
