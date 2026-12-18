# Exemplier -- POSIX system programming examples

[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)

Ce dépôt contient une collection d'exemples de programmation système Unix en C, utilisés dans mes cours à l'université Paris-Est Créteil, France (2011-2014), et à l'ENSICAEN, France (depuis 2016). Ces exemples couvrent divers aspects de la programmation système tels que la gestion des processus, la communication inter-processus, les sockets, et plus encore.

## Table des matières
- [process](process/README.fr.md)
- [shell](shell/README.fr.md)
- [files](files/README.fr.md)
- [memory](memory/README.fr.md)
- [synchronization](synchronization/README.fr.md)
- [interprocess](interprocess/README.fr.md)
  - [sockets](interprocess/README.fr.md#sockets)
- [multiplexing](multiplexing/README.fr.md)
- [threads](threads/README.fr.md)
- [various](various/README.fr.md)

## Utilisation

Pour utiliser ces exemples, assurez-vous de disposer des outils et des environnements nécessaires. La plupart des exemples nécessitent un compilateur C, comme *GCC*, et un environnement "Unix-like". Suivez ces étapes pour exécuter les exemples :

* Clonez le dépôt sur votre machine locale.
* Pour générer l'ensemble des exécutables, lancez la commande `make -C exemplier` à la racine du dépôt (ou `make` dans le dossier `exemplier`). Vous pouvez aussi naviguer dans le sous-dossier de l'exemple que vous souhaitez exécuter et lancer `make`.
* Les programmes graphiques (`moving_window`, `color_*`, `message_viewer`) nécessitent *GTK 3* (`pkg-config gtk+-3.0`) : sans *GTK*, `make` les ignore en le signalant et construit tous les autres. Ces programmes devraient disparaitre à l'avenir.
* Quelques exemples sont propres à Linux (`timer_create()`, `sem_init()`, etc.) : ils le précisent dans leurs en-têtes et dans le README de leur dossier.

## Licence

Ces exemples de code sont fournis sous licence [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0).

----

This repository contains a collection of system programming examples in C, used in courses at Paris-Est Créteil University, France (2011-2014), and ENSICAEN, France (since 2016). These examples cover various aspects of system programming such as process management, interprocess communication, sockets, and more.

## Table of Contents
- [process](process/README.md)
- [shell](shell/README.md)
- [files](files/README.md)
- [memory](memory/README.md)
- [synchronization](synchronization/README.md)
- [interprocess](interprocess/README.md)
  - [sockets](interprocess/README.md#sockets)
- [multiplexing](multiplexing/README.md)
- [threads](threads/README.md)
- [various](various/README.md)

## Usage

To use these examples, ensure you have a C compiler such as *GCC* and a Unix-like environment. Follow these steps to run the examples:

- Clone the repository to your local machine.
- Navigate to the subdirectory containing the example you wish to run.
- Compile the source code by running `make`.
- To build every example at once, run `make -C exemplier` at the root of the repository (or `make` in the `exemplier` directory).
- The graphical programs (`moving_window`, `color_*`, `message_viewer`) require *GTK* 3 (`pkg-config gtk+-3.0`). If *GTK* is not available, `make` will skip these programs, notify you, and build the remaining examples.
- Some examples are specific to Linux (`timer_create()`, `sem_init()`, and others). This is indicated in their header and in the README file of their directory.

## License

These code examples are provided under the [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) License.

