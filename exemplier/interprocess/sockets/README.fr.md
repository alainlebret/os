# Sockets pour la communication réseau

Cette section contient des exemples d'utilisation des sockets pour la communication réseau en C. Voici la liste des fichiers sources, avec un lien vers leur contenu.

| Fichier               | Description | Lien |
|-----------------------|-------------|------|
| rotn_server.c         | Serveur TCP concurrent sur le port `PORT` (5001 par défaut) qui renvoie chaque ligne reçue brouillée par ROT3 ; s'arrête avec un message d'erreur si la socket ne peut pas être créée | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/rotn_server.c) |
| test_sockets.c        | Ouvre 8 sockets (Unix/Internet, flux/datagramme/brut) et attend Ctrl-C, pour les observer avec `lsof -p <PID>` ; les sockets brutes nécessitent les droits root | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/test_sockets.c) |
| testbind1.c           | Illustre la création et l'attachement d'une socket TCP/IP de type flux (port facultatif entre 1 et 65535) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/testbind1.c) |
| testbind2.c           | Illustre la création et l'attachement d'une socket TCP/IP de type flux à un hôte donné (résolu avec `getaddrinfo()`, port 5001) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/testbind2.c) |
| resolve_name.c        | Illustre la résolution d'un nom d'hôte en son ou ses adresses IP avec `getaddrinfo()` (anciennement `testgethostbyname.c` : `gethostbyname()` est obsolète) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/resolve_name.c) |
| echo_server_iterative.c | Exemple fil rouge : serveur d'écho TCP itératif sur le port 5001 (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_server_iterative.c) |
| echo_server_concurrent.c | Exemple fil rouge : serveur d'écho TCP concurrent (un enfant par client, enfants récupérés à la réception de SIGCHLD) (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_server_concurrent.c) |
| echo_server_poll.c | Serveur d'écho TCP qui sert tous ses clients dans un seul processus avec `poll()` (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_server_poll.c) |
| echo_client.c | Exemple fil rouge : client TCP du serveur d'écho, lit chaque écho jusqu'à la fin de ligne (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_client.c) |
| udp_echo_server.c | Exemple fil rouge : récepteur d'écho UDP sur le port 5001 (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/udp_echo_server.c) |
| udp_echo_client.c | Exemple fil rouge : émetteur UDP qui envoie un datagramme et affiche son écho (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/udp_echo_client.c) |
