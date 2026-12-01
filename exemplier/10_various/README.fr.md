# Exemples divers de programmation système

Cette section contient divers exemples liés à la programmation système en C. Voici le fichier source avec un lien vers son contenu sur GitHub.

| Fichier                | Description | Lien |
|------------------------|-------------|------|
| `microseconds_sleep.c` | Utilise `select()` avec tous les fd_sets à NULL et un timeout non nul pour s'endormir pendant une durée donnée en microsecondes (la durée réelle dépend de l'ordonnanceur) ; `sleep()` ne compte que des secondes entières, `usleep()` est obsolète et `nanosleep()` est l'alternative standard | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/10_various/src/microseconds_sleep.c) |
