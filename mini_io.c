#include "mini_lib.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/syscall.h>
extern char **environ;
#define O_DIRECTORY 00200000
int IOBUFFER_SIZE = 2048;
flush_list *list = NULL;

// Calcule la mémoire occupée par les buffers IO alloués
int free_buffer() {
    int total = 0;
    flush_list *curr = list;

    while (curr != NULL) {
        // On récupère la structure MYFILE du maillon courant
        MYFILE *f = curr->F; 

        // Si le fichier a un buffer de lecture alloué, on compte sa taille
        if (f->buffer_read != NULL) {
            total += IOBUFFER_SIZE;
        }

        // Si le fichier a un buffer d'écriture alloué, on compte sa taille
        if (f->buffer_write != NULL) {
            total += IOBUFFER_SIZE;
        }

        curr = curr->next; // On passe au fichier suivant
    }
    
    return total;
}
MYFILE *mini_fopen(char *file, char mode)
{
  MYFILE *F;
  int flags = 0;
  void *p = mini_calloc(sizeof(MYFILE), 1);
  F = p;
  F->buffer_read = NULL;
  F->buffer_write = NULL;
  F->ind_read = -1;
  F->ind_write = -1;
  switch (mode)
  {
  case 'r':
    flags = O_RDONLY;
    break;
  case 'w':
    flags = O_WRONLY | O_CREAT | O_TRUNC;
    break;
  case 'b':
    flags = O_RDWR | O_CREAT | O_TRUNC;
    break;
  case 'a':
    flags = O_WRONLY | O_CREAT | O_APPEND;
    break;
  }

  if (flags & O_CREAT)
    F->fd = open(file, flags, 0666);
  else
    F->fd = open(file, flags);

  if (F->fd == -1)
  {
    return NULL; // Erreur d'ouverture
  }

  void *A = mini_calloc(sizeof(flush_list), 1);
  flush_list *L = A;
  L->F = F;
  L->next = NULL;
  if (list == NULL)
  {
    list = L;
  }
  else
  {
    flush_list *temp = list;
    list = L;
    L->next = temp;
  }
  return F;
}

int mini_fread(void *buffer, int size_element, int number_element, MYFILE *file)
{
  int total_bytes = size_element * number_element;
  int bytes_read = 0;
  int lues = 0;
  int copie = 0;

  if (file->ind_read == -1)
  {
    file->buffer_read = mini_calloc(1, IOBUFFER_SIZE);
    if (file->buffer_read == NULL)
      return -1;
  }

  // Lecture des données depuis buffer_read vers buffer utilisateur
  char *dest = (char *)buffer;

  while (bytes_read < total_bytes)
  {

    // Si le buffer_read est vide → recharger
    if (file->ind_read >= IOBUFFER_SIZE || file->ind_read < 0)
    {
      int r = read(file->fd, file->buffer_read, IOBUFFER_SIZE);
      if (r < 0)
        return -1;
      if (r == 0)
        break; // EOF

      file->ind_read = 0;
    }

    int need = total_bytes - bytes_read;
    copie = IOBUFFER_SIZE - file->ind_read;
    if (need > copie)
      lues = copie;
    else
      lues = need;
    for (int i = bytes_read; i < lues + bytes_read; i++)
    {
      dest[i] = ((char *)file->buffer_read)[file->ind_read];
      file->ind_read++;
    }

    bytes_read += lues;
  }

  return bytes_read;
}

int mini_fwrite(void *buffer, int size_element, int number_element, MYFILE *file)
{
  if (file->ind_write == -1)
  {
    file->buffer_write = mini_calloc(1, IOBUFFER_SIZE);
    if (file->buffer_write == NULL)
      return -1;
    file->ind_write = 0;
  }
  char *src = buffer;
  char *des = file->buffer_write;

  int total = number_element * size_element;
  int ecris, copie = 0, i;
  int lues;

  while (copie < total)
  {
    if (file->ind_write >= IOBUFFER_SIZE)
    {
      ecris = write(file->fd, des, IOBUFFER_SIZE);
      if (ecris == -1)
        return -1;
      file->ind_write = 0;
    }
    int place = IOBUFFER_SIZE - file->ind_write;
    int need = total - copie;
    if (need < place)
      lues = need;
    else
      lues = place;

    for (i = copie; i < copie + lues; i++)
    {
      des[file->ind_write] = src[i];
      file->ind_write++;
    }
    copie += lues;
  }
  return copie;
}

int mini_fflush(MYFILE *file)
{
  if (file->ind_write < 0)
    return -1;
  int ecris = write(file->fd, file->buffer_write, file->ind_write);
  if (ecris < 0)
    return -1;
  file->ind_write = 0;
  return ecris;
}

int mini_fclose(MYFILE *file)
{
  mini_fflush(file);
  if ((close(file->fd)) < 0)
  {
    return -1;
  }
  flush_list *temp = list;
  flush_list *prec;
  if (temp->F == file)
  {
    list = temp->next;
    temp->next = NULL;
    mini_free(temp);
  }
  else
  {
    while (temp != NULL && temp->F != file)
    {

      prec = temp;
      temp = temp->next;
    }
    if (temp != NULL)
    {
      prec->next = temp->next;
      if (temp->next != NULL)
        temp->next = NULL;
      mini_free(temp);
    }
  }

  if (file->buffer_read != NULL)
    mini_free(file->buffer_read);
  if (file->buffer_write != NULL)
    mini_free(file->buffer_write);
  mini_free(file);
  return 0;
}

int mini_fgetc(MYFILE *file)
{
  char c;
  int x = mini_fread(&c, 1, 1, file);
  if (x > 0)
    return (int)c;
  return -1;
}
int mini_fputc(MYFILE *file, char c)
{

  int x = mini_fwrite(&c, 1, 1, file);
  if (x < 0)
    return -1;
  return (int)c;
}

int mini_touch(char *filename)
{
  MYFILE *F;
  char mode = 'a';
  F = mini_fopen(filename, mode);
  if (F == NULL)
    return -1;
  mini_fclose(F);
  return 0;
}

int mini_cp(char *src, char *dest)
{
  int c;
  char mode1 = 'r';
  char mode2 = 'w';
  MYFILE *S = mini_fopen(src, mode1);
  if (S == NULL)
    return -1;
  MYFILE *D = mini_fopen(dest, mode2);
  if (D == NULL)
  {
    mini_fclose(S);
    return -1;
  }
  while ((c = mini_fgetc(S)) > 0)
  {
    int d = mini_fputc(D, c);
    if (c != d)
      break;
  }
  mini_fclose(S);
  mini_fclose(D);
  return 0;
}

int mini_echo(char *chaine)
{
  mini_printf(chaine);
  mini_printf("\n");
  return 0;
}

int mini_cat(char *file)
{
  MYFILE *F = mini_fopen(file, 'r');
  if (F == NULL)
    return -1;
  int c;
  char buff[2];
  while ((c = mini_fgetc(F)) > 0)
  {
    buff[0] = c;
    buff[1] = '\0';
    mini_printf(buff);
  }
  mini_fclose(F);
  return 0;
}

int mini_head(char *file, int n)
{
  MYFILE *F = mini_fopen(file, 'r');
  if (F == NULL)
    return -1;
  int count = 0, c;
  char buff[2];
  while ((c = mini_fgetc(F)) != -1 && count < n)
  {
    buff[0] = c;
    buff[1] = '\0';
    mini_printf(buff);
    if (c == '\n')
      count++;
  }
  mini_fclose(F);
  return 0;
}

int mini_tail(char *file, int n)
{
  MYFILE *F = mini_fopen(file, 'r');
  if (F == NULL)
    return -1;
  int count = 0, c;
  char buff[2];
  while ((c = mini_fgetc(F)) != -1)
  {
    if (c == '\n')
      count++;
  }
  mini_fclose(F);
  F = mini_fopen(file, 'r');
  if (F == NULL)
    return -1;

  int i = 0;
  while ((c = mini_fgetc(F)) != -1)
  {
    if (i >= count - n)
    {
      buff[0] = c;
      buff[1] = '\0';
      mini_printf(buff);
    }
    if (c == '\n')
      i++;
  }
  mini_fclose(F);
  return 0;
}

int mini_clean(char *file)
{
  MYFILE *F = mini_fopen(file, 'w');
  if (F == NULL)
    return -1;

  mini_fclose(F);
  return 0;
}

int mini_grep(char *text, char *file)
{
  MYFILE *F = mini_fopen(file, 'r');
  if (F == NULL)
    return -1;

  int c, i = 0;

  char *buffer = mini_calloc(1, 1024);
  void *p = buffer;

  while ((c = mini_fgetc(F)) != -1)
  {
    buffer[i] = c;
    i++;

    if (c == '\n' || i >= 1023)
    {
      buffer[i] = '\0';

      int j;
      int l1 = mini_strlen(buffer);
      int l2 = mini_strlen(text);

      // On parcourt chaque lettre de la ligne
      for (j = 0; j < l1; j++)
      {
        int k = 0;
        int match = 1; // On suppose que ça matche

        // On vérifie si le mot 'text' commence ici
        while (k < l2)
        {
          if (buffer[j + k] != text[k])
          {
            match = 0; // Ah non, ça ne matche pas
            break;
          }
          k++;
        }

        // Si match est resté à 1, c'est qu'on a trouvé tout le mot
        if (match == 1)
        {
          mini_echo(buffer);
          break;
        }
      }

      i = 0;
    }
  }

  mini_fclose(F);
  mini_free(p);
  return 0;
}

int mini_wc(char *file)
{
  MYFILE *F = mini_fopen(file, 'r');
  if (F == NULL)
    return -1;
  int c, count = 0;
  int d = 0;
  while ((c = mini_fgetc(F)) != -1)
  {
    if (c == ' ' || c == '\n' || c == '\t')
      d = 0;
    else
    {
      if (d == 0)
        count++;
      d = 1;
    }
  }
  mini_fclose(F);
  return count;
}

int mini_ls(char *path)
{
  MYFILE *F = mini_fopen(path, 'r');
  if (F == NULL)
    return -1;

  void *p = mini_calloc(1, 1024);
  char *buffer = p;
  int lues = 1;
  while ((lues = syscall(SYS_getdents, F->fd, buffer, 1024)) > 0)
  {
    int pos = 0;
    char buf1[20];
    char buf2[20];
    char bufflen[1024];
    while (pos < lues)
    {
      linux_dirent *d = (struct linux_dirent *)(buffer + pos);
      pos += d->d_reclen;

      struct stat info;
      mini_strcpy(path, bufflen);
      int taille = mini_strlen(bufflen);
      bufflen[taille] = '/';
      

      mini_strcpy(d->d_name, &bufflen[taille + 1]);

      syscall(SYS_stat, bufflen, &info);
      int_to_string(info.st_mode, buf1);
      mini_printf(buf1);
      mini_printf("\t");
      mini_printf(d->d_name);
      mini_printf("\t");
      int_to_string(info.st_size, buf2);
      mini_printf(buf2);
      mini_printf("\n");
    }
  }
  mini_fclose(F);
  mini_free(p);
  return 0;
}

int mini_chmod(char *filename, char *mode_str)
{
  int mode = 0;
  char c;
  int x = mini_strlen(mode_str);
  for (int i = 0; i < x; i++)
  {
    c = mode_str[i];

    mode = (mode * 8) + (c - '0');
  }
  int r = syscall(SYS_chmod, filename, mode);
  if (r == 0)
    return 0;
  return -1;
}

int mini_cp1(char *src, char *des)
{
  MYFILE *S = mini_fopen(src, 'r');
  if (S == NULL)
    return -1;
  MYFILE *D = mini_fopen(des, 'w');
  if (D == NULL)
  {
    mini_fclose(S);
    return -1;
  }
  void *buffer = mini_calloc(1, 2024);
  int lues;
  while ((lues = mini_fread(buffer, 1, 2024, S)) > 0)
  {
    int ecris = mini_fwrite(buffer, 1, lues, D);
    if (ecris != lues)
    {
      mini_echo("tous les octets ne sont pas écris");
      break;
    }
  }
  mini_fclose(S);
  mini_fclose(D);
  mini_free(buffer);

  return 0;
}

int mini_ln(char *src, char *dest)
{
  int r = syscall(SYS_symlink, src, dest);
  if (r < 0)
  {
    mini_perror("syscall symbolique failed \n");
    return -1;
  }
  return 0;
}

int mini_quickdiff(char *src, char *dest)
{
  MYFILE *S = mini_fopen(src, 'r');
  if (S == NULL)
  {
    mini_perror("open S failed \n");
    return -1;
  }
  MYFILE *D = mini_fopen(dest, 'r');
  if (D == NULL)
  {
    mini_perror("Open D failed \n");
    mini_fclose(S);
    return -1;
  }
  void *p1 = mini_calloc(1, 2048);
  char *bufferS = p1;
  void *p2 = mini_calloc(1, 2048);
  char *bufferD = p2;
  int c, d, i = 0, j = 0;
  while (1)
  {
    (c = mini_fgetc(S)) ;
    (d = mini_fgetc(D)) ;
    if (c == -1 && d == -1)
      break;
    while (c != '\n' && c != -1)
    {
      bufferS[i] = c;
      i++;
      c = mini_fgetc(S);
    }
    bufferS[i] = '\0';
    while (d != '\n' && d != -1)
    {
      bufferD[j] = d;
      j++;
      d = mini_fgetc(D);
    }
    bufferD[j] = '\0';
    if (mini_strcmp(bufferD, bufferS) != 0)
    {
      mini_echo(bufferD);
      mini_echo(bufferS);
    }
    i = 0;
    j = 0;
  }
  mini_fclose(S);
  mini_fclose(D);
  mini_free(p1);
  mini_free(p2);
  return 0;
}

int mini_mkdir(char *path)
{
  int r = syscall(SYS_mkdir, path, 0777);
  if (r != 0)
  {
    mini_perror("mkdir failed \n");
    return -1;
  }
  return 0;
}

int mini_mv(char *src, char *dest)
{
  int r = syscall(SYS_rename, src, dest);
  if (r != 0)
  {
    mini_perror("rename(mv) failled \n ");
    return -1;
  }
  return 0;
}

int mini_rm(char *file)
{
  struct stat info;
  if (syscall(SYS_stat, file, &info) < 0)
  {
    mini_perror("Le fichier n'existe pas ou erreur stat \n");
    return -1;
  }
  if (S_ISREG(info.st_mode) == 0)
  {
    mini_perror("ce n'est pas fichier \n");
    return -1;
  }
  int r = syscall(SYS_unlink, file);
  if (r != 0)
  {
    mini_perror("unlunk(rm) failed \n");
    return -1;
  }
  return 0;
}

int mini_rmdir(char *path)
{
  struct stat info;
  if (syscall(SYS_stat, path, &info) < 0)
  {
    mini_perror("Le fichier n'existe pas ou erreur stat \n");
    return -1;
  }
  if (S_ISDIR(info.st_mode) == 0)
  {
    mini_perror("ce n'est pas répertoire \n");
    return -1;
  }
  int r = syscall(SYS_rmdir, path);
  if (r != 0)
  {
    mini_perror("rmdir failed \n");
    return -1;
  }
  return 0;
}

int mini_cd(char *path)
{
  int r = syscall(SYS_chdir, path);
  if (r != 0)
  {
    mini_perror("sys_chdir failed \n");
    return -1;
  }
  return 0;
}

int mini_env(void)
{
  int i = 0;
  while (environ[i] != NULL)
  {
    mini_echo(environ[i]);
    i++;
  }
  return 0;
}

char *mini_getenv(char *name)
{
  int i = 0, j, count = 0;
  int l = mini_strlen(name);

  while (environ[i] != NULL)
  {
    for (j = 0; j < l; j++)
    {
      if (environ[i][j] == name[j])
      {
        count++;
      }
      if (environ[i][count] == '=' && count == l)
      {
        return (environ[i] + l + 1);
      }
    }
    i++;
    count = 0;
  }
  return NULL;
}
int mini_export(char *string)
{
    int n = 0;
    while (environ[n] != NULL) n++;

    // On alloue (n+2) pointeurs : les existants + le nouveau + NULL
    void *p = mini_calloc(n + 2, sizeof(char *));
    char **new_environ = p;

    for (int i = 0; i < n; i++) {
        new_environ[i] = environ[i];
    }

    new_environ[n] = string;
    new_environ[n + 1] = NULL;

    environ = new_environ;
    return 0;
}
void traiter_commande(char *buffer){

    char *new_argv[2048];
    char full_path[1024];
    char *pat_env;
    int lues = mini_strlen(buffer);
    int j = 1;
    
    new_argv[0] = buffer;

    for (int i = 0; i < lues; i++) {
        if (buffer[i] == ' ') {
            buffer[i] = '\0';
            while (i + 1 < lues && buffer[i + 1] == ' ') {
                i++;
            }
            new_argv[j] = &buffer[i + 1];
            j++;
        }
    }
    new_argv[j] = NULL;

    // Si la commande est vide, on arrête
    if (new_argv[0] == NULL || mini_strlen(new_argv[0]) == 0) 
                    return;

    if (mini_strcmp(new_argv[0], "exit") == 0) {
        mini_echo("à plus\n");
        mini_exit();
    }
    if (mini_strcmp(new_argv[0], "cd") == 0) {
        mini_cd(new_argv[1]);
        return;
    }
    if (mini_strcmp(new_argv[0], "env") == 0) {
        mini_env();
        return;
    }
    if (mini_strcmp(new_argv[0], "export") == 0) {
        mini_export(new_argv[1]);
        return;
    }

    // 3. Gestion du Background (&) 
    int background = 0;
    if (j > 0 && mini_strcmp(new_argv[j-1], "&") == 0) {
        new_argv[j-1] = NULL; // On retire le &
        background = 1;       // On active le flag
    }

    // 4. Exécution (Fork)
    int fd = fork();
    
    if (fd == -1) {
        mini_perror("fork failed\n");
        return;
    }


    // --- LE FILS ---
    else if (fd == 0) {
        
    
        int i = 0;
        while(new_argv[i] != NULL) {
            
            if(mini_strcmp(new_argv[i], ">>") == 0){
                if (new_argv[i+1] == NULL){ 
                  mini_perror("Syntax error >>\n"); 
                  mini_exit(); 
                }
                
                MYFILE *F = mini_fopen(new_argv[i+1], 'a');
                if(F==NULL) { 
                  mini_perror("fopen failed\n"); 
                  mini_exit(); 
                }
                
                dup2(F->fd, 1);
                mini_fclose(F);
                new_argv[i] = NULL; // On coupe la commande
            }
            // > Ajouté pour être complet
            else if(mini_strcmp(new_argv[i], ">") == 0){
                if (new_argv[i+1] == NULL) { 
                  mini_perror("Syntax error >\n"); 
                  mini_exit(); 
                }
                MYFILE *F = mini_fopen(new_argv[i+1], 'w'); 
                if(F==NULL) { 
                  mini_perror("fopen failed\n"); 
                  mini_exit(); 
                }
                
                dup2(F->fd, 1);
                mini_fclose(F);
                new_argv[i] = NULL;
            }
            // 2> (Overwrite Stderr)
            else if(mini_strcmp(new_argv[i], "2>") == 0){
                if (new_argv[i+1] == NULL) { 
                  mini_perror("Syntax error 2>\n"); 
                  mini_exit(); 
                }
                MYFILE *F = mini_fopen(new_argv[i+1], 'w');
                if(F==NULL) { 
                  mini_perror("fopen failed\n");
                   mini_exit(); 
                  }
                
                dup2(F->fd, 2); // Vers 2
                mini_fclose(F);
                new_argv[i] = NULL;
            }
            // 2>> (Append Stderr)
            else if(mini_strcmp(new_argv[i], "2>>") == 0){
                if (new_argv[i+1] == NULL) { 
                  mini_perror("Syntax error 2>>\n"); 
                  mini_exit(); 
                }
                MYFILE *F = mini_fopen(new_argv[i+1], 'a');
                if(F==NULL) { 
                  mini_perror("fopen failed\n"); 
                  mini_exit(); 
                }
                
                dup2(F->fd, 2); // Vers 2
                mini_fclose(F);
                new_argv[i] = NULL;
            }
            else {
                i++;
            }
        }

        // B. Exécution (PATH ou Absolu)
        if (execve(new_argv[0], new_argv, environ) == -1) {
            pat_env = mini_getenv("PATH");
            if (pat_env == NULL) {
                mini_perror("PATH not found\n");
                mini_exit();
            }
            
            while(*pat_env != '\0') {
                int index = 0;
                // Copie du dossier
                while(*pat_env != ':' && *pat_env != '\0') {
                    full_path[index] = *pat_env;
                    index++;
                    pat_env++;
                }
                
                // Ajout slash et commande
                full_path[index] = '/';
                index++;
                mini_strcpy(new_argv[0], &full_path[index]);
                
                execve(full_path, new_argv, environ);
                
                if(*pat_env == '\0') break;
                pat_env++; // Sauter le ':'
            }
        }
        
        mini_perror("Command not found\n");
        mini_exit();
    }
   // --- LE PÈRE ---
    else {
        // Si background == 0, on attend. 
        // Si background == 1 (il y avait un &), on n'attend pas.
        if (background == 0) {
            int statut;
            syscall(SYS_wait4, -1, &statut, 0, NULL);
        }
    }
}

// Fonction : Charge ~/.mini_bashrc
void mini_load_profile(){
    char *home = mini_getenv("HOME");
    if (home == NULL) return;

    // Construction manuelle du chemin : HOME + /.mini_bashrc
    char path[1024];
    int i = 0;
    while(home[i] != '\0') {
       path[i] = home[i]; 
       i++; 
      }
    
    char *file = "/.mini_bashrc";
    int k = 0;
    while(file[k] != '\0') { 
      path[i] = file[k]; 
      i++; 
      k++; 
    }
    
    path[i] = '\0';

    // Lecture
    int fd = open(path, 0); // 0 = O_RDONLY
    if (fd == -1) return;

    char buf_file[2048];
    int n = read(fd, buf_file, 2048);
    close(fd);

    if (n <= 0) return;
    buf_file[n] = '\0';

    // Découpage et exécution ligne par ligne
    char *ligne = buf_file;
    for(int x = 0; x < n; x++) {
        if (buf_file[x] == '\n') {
            buf_file[x] = '\0';
            if (mini_strlen(ligne) > 0) {
                traiter_commande(ligne);
            }
            ligne = &buf_file[x+1];
        }
    }
}

// Fonction principale : Boucle de lecture
int mini_shell() {
    void *p = mini_calloc(1, 2024);
    char *buffer = p;
    int lues;

    // 1. Charger le profil au démarrage
    mini_load_profile();

  
    for (;;) {
        mini_echo("mini-shell$ ");
        
        if ((lues = read(0, buffer, 1024)) < 0) {
            mini_perror("read failed \n");
            return -1;
        }

        if (lues <= 1) 
        continue;

        buffer[lues - 1] = '\0'; // Supprime le \n

        // Appel de la fonction 
        traiter_commande(buffer);
        
         
    }
    return 0;
}
long mini_du(char *chemin){
    struct stat info;
    
    if (syscall(SYS_stat, chemin, &info) == -1) {
        return 0; // Si erreur (fichier introuvable ou pas les droits), on compte 0
    }

    // 2. Si c'est un FICHIER normal (pas un dossier)
    // S_ISDIR vérifie si c'est un répertoire. Si ce n'en est pas un, on renvoie juste la taille.
    if (!S_ISDIR(info.st_mode)) {
        return info.st_size;
    }

    // 3. Si c'est un DOSSIER
    long taille_totale = info.st_size; // On compte la taille du dossier lui-même (4096 généralement)

    // On ouvre le dossier pour lire ce qu'il y a dedans
    int fd = syscall(SYS_open, chemin, O_RDONLY | O_DIRECTORY, 0);
    if (fd == -1) {
        return taille_totale; // Si on ne peut pas l'ouvrir, on renvoie au moins sa taille
    }

    char buf[1024];
    int nread;

    // Boucle de lecture des fichiers du dossier (getdents)
    while ((nread = syscall(SYS_getdents, fd, buf, 1024)) > 0) {
        int pos = 0;
        while (pos < nread) {
            struct linux_dirent *d = (struct linux_dirent *)(buf + pos);
            char *nom = d->d_name;

            // IMPORTANT : On ignore "." et ".." sinon boucle infinie !
            if (mini_strcmp(nom, ".") != 0 && mini_strcmp(nom, "..") != 0) {
                
                // --- Construction du nouveau chemin (chemin/nom) ---
                char nouveau_chemin[2048]; // Prévoir large
                
                // Copie du dossier parent
                mini_strcpy(chemin, nouveau_chemin);
                
                // Ajout du slash '/' si pas déjà présent
                int len = mini_strlen(nouveau_chemin);
                if (nouveau_chemin[len - 1] != '/') {
                    nouveau_chemin[len] = '/';
                    nouveau_chemin[len + 1] = '\0';
                    len++;
                }

                // Concaténation du nom du fichier
                int i = 0;
                while (nom[i] != '\0') {
                    nouveau_chemin[len + i] = nom[i];
                    i++;
                }
                nouveau_chemin[len + i] = '\0';

                // --- APPEL RÉCURSIF (Magie !) ---
                // On ajoute la taille de ce sous-élément au total
                taille_totale += mini_du(nouveau_chemin);
            }
            
            // On passe à l'entrée suivante
            pos += d->d_reclen;
        }
    }

    syscall(SYS_close, fd);
    return taille_totale;
}