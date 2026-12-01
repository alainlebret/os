# Pour commencer

## Ce qu'il faut

- Un système de type Unix : Linux, macOS, ou Windows avec
  [WSL](https://learn.microsoft.com/fr-fr/windows/wsl/install) (les exemples
  utilisent des appels système POSIX, que Windows lui-même ne fournit pas).
- Un compilateur C et `make` : `gcc` sous Linux
  (`sudo apt install build-essential` sous Debian ou Ubuntu) ; sous macOS, les
  Command Line Tools (`xcode-select --install`), où `gcc` est Clang.
- Facultatif : GTK 3, pour les programmes graphiques (`moving_window`,
  `color_*`, `message_viewer`) : `sudo apt install libgtk-3-dev` sous Debian ou
  Ubuntu, `brew install gtk+3` sous macOS. Sans GTK, `make` les ignore en le
  signalant.
- Pour les exemples en Rust : une chaîne de compilation Rust
  ([rustup](https://rustup.rs)).

## Compiler les exemples en C

```sh
git clone https://github.com/alainlebret/os.git
cd os
make -C exemplier            # tous les chapitres
make -C exemplier/1_process  # un seul chapitre
```

Chaque chapitre place ses programmes dans son propre dossier `bin/`. Lancez-les
depuis le dossier du chapitre, car certains ouvrent des fichiers désignés par
un chemin relatif :

```sh
cd exemplier/1_process
./bin/process_01
```

`make clean` supprime les fichiers objets, `make distclean` aussi les
programmes.

## Linux et macOS

La plupart des exemples fonctionnent sur les deux systèmes. Quelques-uns
utilisent des interfaces que macOS ne fournit pas ; ils le signalent dans leur
en-tête et dans le README de leur chapitre (affiché en haut de chaque page de
chapitre) :

- les sémaphores anonymes (`sem_init()`) : Linux uniquement ; sous macOS,
  utilisez des sémaphores nommés (`sem_open()`) ;
- les minuteries POSIX (`timer_create()`, `SIGRTMIN`) : Linux uniquement ;
- les files de messages POSIX (`mq_open()`) : Linux ; sous macOS, par
  l'émulation `macosx_mqueue` du chapitre *Communication entre processus*.

## Lancer les exemples en Rust

Les exemples en Rust forment un seul *workspace* Cargo :

```sh
cd exemplier-rust
cargo build              # tous les exemples
cargo run -p process_05  # un seul exemple
```

Chacun correspond au fichier C de même nom.
