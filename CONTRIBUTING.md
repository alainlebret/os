# Contribuer / Contributing

## Signaler une erreur ou poser une question

Ouvrez une [issue](https://github.com/alainlebret/os/issues/new/choose) et
choisissez "Erreur dans un exemple" ou "Question". Pour une erreur,
indiquez l'exemple, votre système, les commandes lancées et le message
obtenu, copié tel quel.

## Proposer une modification

1. Un exemple montre un seul mécanisme, dans un programme court et complet.
2. Chaque fichier commence par l'en-tête de licence des autres fichiers, puis
   un commentaire `@file` / `@brief` qui dit ce que montre l'exemple.
3. Le code se compile sans avertissement : `make` dans le dossier du chapitre
   (`-Wall -Wextra -pedantic -std=c11`) ; pour Rust, `cargo fmt --check` et
   `cargo clippy -- -D warnings` dans `exemplier-rust/` ; pour les scripts,
   `shellcheck`. La CI refuse tout avertissement sous Linux.
4. Un nouvel exemple est ajouté au tableau du chapitre, dans `README.md`
   (anglais) et `README.fr.md` (français) : il apparaît alors aussi sur le
   [site](https://alainlebret.com/os/fr/). S'il se termine seul, sans
   clavier, il est aussi ajouté à `exemplier/tests/examples.txt`, avec la
   sortie attendue si elle est toujours la même.
5. Ouvrez une pull request : la CI compile tout sous Linux et macOS, puis
   lance les exemples de `exemplier/tests/examples.txt`, aussi avec
   AddressSanitizer et UBSan. Les mêmes essais se lancent en local, après
   `make`, avec les scripts de `exemplier/tests/` : `run_examples.sh`,
   `run_servers.sh` (serveurs et clients) et `run_shell.sh` (scripts).

-----

## Report a bug or ask a question

Open an [issue](https://github.com/alainlebret/os/issues/new/choose) and
choose "Bug in an example" or "Question". For a bug, give the example, your
system, the commands you ran and the message you got, copied as is.

## Propose a change

1. An example shows one mechanism, in a short and complete program.
2. Every file starts with the license header of the other files, then a
   `@file` / `@brief` comment that says what the example shows.
3. The code builds without warnings: `make` in the chapter directory
   (`-Wall -Wextra -pedantic -std=c11`); for Rust, `cargo fmt --check` and
   `cargo clippy -- -D warnings` in `exemplier-rust/`; for scripts,
   `shellcheck`. The CI refuses any warning on Linux.
4. A new example is added to the table of its chapter, in `README.md`
   (English) and `README.fr.md` (French): it then also shows on the
   [website](https://alainlebret.com/os/). If it ends by itself,
   without the keyboard, it is also added to `exemplier/tests/examples.txt`,
   with the expected output if it is always the same.
5. Open a pull request: the CI builds everything on Linux and macOS, then
   runs the examples of `exemplier/tests/examples.txt`, also with
   AddressSanitizer and UBSan. The same tests run locally, after `make`, with
   the scripts of `exemplier/tests/`: `run_examples.sh`, `run_servers.sh`
   (servers and clients) and `run_shell.sh` (scripts).
