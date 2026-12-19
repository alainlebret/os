# Exemples de synchronisation

## Verrouillage de fichiers

Cette sous-section porte sur les mécanismes de verrouillage de fichiers en C à des fins de synchronisation. Voici le fichier source avec un lien vers son contenu.

| Fichier       | Description                                                             | Lien                                                                                                           |
|---------------|-------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------|
| `lock_file.c` | Verrouille le fichier `/tmp/test_lock` avec `lockf()` : le lancer deux fois (`./lock_file & ./lock_file`) : le second processus réessaie toutes les secondes ("already locked") jusqu'à ce que le premier déverrouille (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/file_locking/src/lock_file.c) |


## Sémaphores

Cette sous-section porte sur l'utilisation des sémaphores pour la synchronisation en C. Voici la liste des fichiers sources avec des liens vers leur contenu.

| Fichier             | Description                                                                                          | Lien                                                                                                               |
|---------------------|------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------|
| `posix_prod_cons.c` | Producteur/consommateur entre deux processus enfants : tampon circulaire dans une mémoire partagée POSIX, trois sémaphores nommés `empty`, `full`, `mutex` (Ctrl-C pour arrêter) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/posix_prod_cons.c) |
| `posix_semaphore.c` | P/V interactif sur un sémaphore POSIX nommé (le lancer dans deux terminaux ; `x` le détruit)                                 | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/posix_semaphore.c) |
| `unix_prod_cons.c`  | Producteur/consommateur avec des sémaphores System V (Ctrl-C arrête les enfants ; le parent, qui l'ignore dès le départ, supprime les objets IPC)              | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/unix_prod_cons.c)  |
| `unix_semaphore.c`  | P/V interactif sur un sémaphore System V ; usage : `unix_semaphore key`, avec une clé supérieure ou égale à 1 (le lancer dans deux terminaux)       | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/unix_semaphore.c)  |
| `cnt_thread_semaphore.c` | Exemple fil rouge, correction 1 : compteur partagé protégé par un sémaphore anonyme (**Linux uniquement** : `sem_init()` n'est pas implémenté sur macOS) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/cnt_thread_semaphore.c) |
| `cnt_fork_named_semaphore.c` | Exemple fil rouge, correction 1, version fork : compteur en mémoire partagée protégé par un sémaphore nommé (très lent sur macOS avec la valeur par défaut de `NB_ITERS`) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/cnt_fork_named_semaphore.c) |
| `prod_cons_3_semaphores.c` | Producteur/consommateur entre deux threads avec un tampon circulaire et trois sémaphores `empty`, `full`, `mutex` (**Linux uniquement** : `sem_init()` n'est pas implémenté sur macOS) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/prod_cons_3_semaphores.c) |
| `prod_cons_buffer_full.c` | Ce qui se passe quand un tampon de trois cases est plein : le producteur attend sans détenir le mutex, jusqu'à ce que le consommateur retire une page (**Linux uniquement**) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/semaphores/src/prod_cons_buffer_full.c) |


## Exemples divers

Cette sous-section contient divers exemples liés aux mécanismes de synchronisation en C. Voici la liste des fichiers sources avec des liens vers leur contenu.

| Fichier                             | Description                                                                                  | Lien                                                                                                                            |
|-------------------------------------|----------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------|
| `color_displayer.c`                 | Fenêtre Gtk qui lit la valeur RGB de sa couleur de fond dans une mémoire partagée                          | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/color_displayer.c)                 |
| `color_displayer_without_synchro.c` | Fenêtre Gtk qui lit la valeur RGB de sa couleur de fond dans une mémoire partagée (version non synchronisée) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/color_displayer_without_synchro.c) |
| `color_writer.c`                    | Un processus qui modifie une valeur RGB dans une mémoire partagée, protégée par un sémaphore nommé ; Ctrl-C termine la boucle et supprime la mémoire partagée et le sémaphore (nécessite GTK 3 pour l'afficheur)         | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/color_writer.c)                    |
| `color_writer_without_synchro.c`    | Idem sans sémaphore (version non synchronisée) ; Ctrl-C supprime la mémoire partagée                | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/color_writer_without_synchro.c)    |
| `without_synchro.c`                 | Le parent et l'enfant décrémentent une valeur partagée sans synchronisation (situation de compétition volontaire)         | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/without_synchro.c)                 |
| `cnt_thread.c` | Exemple fil rouge : deux threads incrémentent un compteur partagé sans protection (mises à jour perdues) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/cnt_thread.c) |
| `cnt_fork.c` | Exemple fil rouge : même échec de synchronisation avec deux processus enfants et une mémoire partagée POSIX (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/cnt_fork.c) |
| `cnt_thread_mutex.c` | Exemple fil rouge, correction 2 : compteur partagé protégé par un mutex (également dans le chapitre "Threads") (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/cnt_thread_mutex.c) |
| `cnt_thread_atomic.c` | Exemple fil rouge, correction 3 : compteur partagé de type C11 `atomic_uint` (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/cnt_thread_atomic.c) |
| `alarm_temperature.c` | Variable de condition : un thread d'alarme attend que la température mesurée sorte de la plage de 16 à 24 °C (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/alarm_temperature.c) |
| `alarm_temperature_broadcast.c` | Variante avec deux threads d'alarme réveillés par `pthread_cond_broadcast()` (un prédicat par thread) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/alarm_temperature_broadcast.c) |
| `prod_cons_conditions.c` | Producteur/consommateur entre deux threads avec un tampon circulaire, un mutex et deux variables de condition (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/prod_cons_conditions.c) |
| `deadlock_two_mutexes.c` | Deux threads prennent deux mutex, dans le même ordre (`same`) ou en ordre inverse (`opposite` : interblocage, Ctrl-C pour arrêter) (cours, chapitre "Synchronisation") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/synchronization/various/src/deadlock_two_mutexes.c) |
