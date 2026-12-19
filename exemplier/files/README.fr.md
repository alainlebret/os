# Exemples sur les fichiers et les répertoires

Cette section contient des exemples liés aux opérations sur les fichiers en C. Voici la liste des fichiers sources avec leur description et des liens vers leur contenu.

| Fichier              | Description                                                               | Lien |
|----------------------|---------------------------------------------------------------------------|------|
| `file_copy.c`        | Copie le texte saisi au clavier dans le fichier `file.out` avec `read()`/`write()` (Ctrl-D pour terminer)            | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/file_copy.c) |
| `file_create.c`      | Montre l'utilisation de `open()` pour créer un nouveau fichier                     | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/file_create.c) |
| `file_open_close.c`  | Ouvre `data.txt` puis le ferme, en vérifiant le retour de chaque appel système : `perror()` affiche la cause de l'erreur si le fichier n'existe pas (cours, chapitre "Introduction") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/file_open_close.c) |
| `file_createhuge.c`  | Utilise `lseek()` pour créer un fichier énorme                                      | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/file_createhuge.c) |
| `file_hexdump.c`     | Utilise `read()` pour afficher le dump hexadécimal d'un fichier, 20 octets par ligne avec leurs caractères ASCII                   | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/file_hexdump.c) |
| `fs_block.c`         | Utilise `statvfs()` pour extraire les informations sur la taille des blocs                        | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/fs_block.c) |
| `dup_01.c`           | Montre `dup()` : crée un descripteur de fichier dupliqué (plus petit numéro disponible) qui partage la même description de fichier ouvert | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/dup_01.c) |
| `dup_02.c`           | Montre `dup2()` : redirige stdout vers le fichier `output.txt` (comme sur la diapositive), en reproduisant l'opérateur shell `> file` | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/dup_02.c) |
| `dup_03.c`           | Montre `pipe()` + `dup2()` : reproduit l'opérateur de tube du shell `\|` en connectant le stdout de l'enfant au tube lu par le parent jusqu'à EOF | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/dup_03.c) |
| `fork_shared_offset.c` | Après `fork()`, le parent et l'enfant partagent la position (offset) dans le fichier : l'enfant lit `abc`, puis le parent lit `def` (cours, chapitre "Fichiers et descripteurs", exercice 1) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/fork_shared_offset.c) |
| `shared_log.c`       | Deux processus écrivent chacun cinq lignes dans le même journal `log.txt` : cinq lignes au total sans `O_APPEND`, dix avec `./bin/shared_log append` (cours, chapitre "Fichiers et descripteurs", problème du journal) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/files/src/shared_log.c) |
