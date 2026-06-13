# Projet Programmation Système : Mini-GLIBC & Mini-Shell

## 📝 Description du Projet

Ce projet a été réalisé dans le cadre du module de Programmation Système à l'INSA Centre Val de Loire. L'objectif principal est de ré-implémenter une version minimaliste de la bibliothèque standard C (GLIBC) en s'appuyant **uniquement sur des appels système directs** (syscalls). 

À partir de cette fondation, le projet s'articule autour de trois grands axes :
1. La création d'une bibliothèque système personnalisée (gestion mémoire, chaînes, E/S).
2. La réécriture des commandes UNIX classiques.
3. Le développement d'un interpréteur de commandes (Mini-Shell) interactif.

---

## 🏗️ Architecture et Modules (Mini-GLIBC)

La bibliothèque est construite autour du fichier d'en-tête principal `mini_lib.h` et se divise en trois composants :

### 1. Gestion de la mémoire (`mini_memory.c`)
Ré-implémentation de l'allocation dynamique en utilisant l'appel système `sbrk`.
* **Fonctionnalités :** `mini_calloc`, `mini_free`, `mini_exit`.
* **Mécanisme :** Suivi des zones mémoire allouées via une liste chaînée (structure `malloc_element`) permettant de mémoriser la taille, le statut (libre/utilisé) et de recycler les blocs libérés pour optimiser l'espace.

### 2. Gestion des chaînes de caractères (`mini_string.c`)
Manipulation des entrées/sorties standard et des chaînes de caractères.
* **Fonctionnalités :** `mini_printf`, `mini_scanf`, `mini_strlen`, `mini_strcpy`, `mini_strcmp`, `mini_perror`.
* **Mécanisme :** Implémentation d'un buffer global de 1024 octets pour minimiser les appels système `write`. La mémoire tampon est automatiquement vidée (flush) lors d'un saut de ligne ou lorsque le buffer est plein.

### 3. Gestion des Entrées/Sorties (`mini_io.c`)
Système de lecture et d'écriture bufferisées dans les fichiers.
* **Fonctionnalités :** `mini_fopen`, `mini_fread`, `mini_fwrite`, `mini_fflush`, `mini_fclose`, `mini_fgetc`, `mini_fputc`.
* **Mécanisme :** Utilisation de la structure `MYFILE` contenant les descripteurs de fichiers (`open`) et des buffers internes de lecture/écriture (2048 octets) pour optimiser les appels `read` et `write`. Fermeture et vidage sécurisés lors du `mini_exit`.

---

## 🛠️ Commandes Système Implémentées

En s'appuyant exclusivement sur notre `Mini-GLIBC`, les commandes système suivantes ont été recréées :

| Commande | Description |
| :--- | :--- |
| `mini_touch` | Crée un fichier vide s'il n'existe pas. |
| `mini_cp` | Copie un fichier source vers une destination. |
| `mini_echo` | Affiche la chaîne passée en paramètre. |
| `mini_cat` | Affiche le contenu d'un fichier. |
| `mini_head` / `tail` | Affiche les N premières/dernières lignes d'un fichier. |
| `mini_grep` | Affiche toutes les lignes contenant un mot spécifique. |
| `wc` | Affiche le nombre de mots d'un fichier. |
| `mini_ls` | Liste les fichiers d'un répertoire (façon `ls -l`). |
| `mini_chmod` | Modifie les droits d'un fichier (ex: 777, 666). |
| `mini_rm` / `rmdir`| Supprime un fichier régulier ou un répertoire. |
| Autres | `mini_clean`, `mini_ln`, `mini_quickdiff`, `mini_mkdir`, `mini_mv`. |

---

## 🐚 Mini-Shell Interprèteur

Un véritable terminal interactif permettant d'exécuter des commandes de manière continue, basé sur le duo d'appels système `fork` / `wait`.

### Fonctionnalités du Shell :
* **Commandes Internes (Built-ins) :**
  * `mini_cd` : Changement de répertoire courant.
  * `mini_env` : Affichage des variables d'environnement.
  * `mini_getenv` : Récupération d'une variable spécifique.
  * `mini_export` : Ajout d'une variable au format "variable=valeur".
  * `exit` : Fermeture propre du shell.
* **Gestion des Redirections et Processus :**
  * Redirection des flux de sortie standard et erreur : `>>`, `2>`, `2>>`.
  * Exécution de processus en arrière-plan avec `&`.
* **Configuration :** 
  * Chargement automatique du fichier d'initialisation `~/.mini_bashrc` au lancement du shell.

---

## 🚀 Utilisation et Compilation

```bash
# Compilation
gcc -Wall main.c mini_memory.c mini_string.c mini_io.c -o mini_shell

# Exécution du shell
./mini_shell
