<p align="center"><img src="figures/programmation-systeme.svg" alt="Processus de l'espace utilisateur et objets du noyau (fichier, tube, sémaphore, file de messages, socket, signal), reliés par leurs appels système / User-space processes and kernel objects, linked by their system calls" title="Programmation système POSIX / POSIX system programming" width="900"></p>

[![CI](https://github.com/alainlebret/os/actions/workflows/ci.yml/badge.svg)](https://github.com/alainlebret/os/actions/workflows/ci.yml)
[![Docs](https://github.com/alainlebret/os/actions/workflows/docs.yml/badge.svg)](https://alainlebret.com/os/)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://www.apache.org/licenses/LICENSE-2.0)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25377771.svg)](https://doi.org/10.5281/zenodo.25377771)

## Systèmes d'exploitation

Les exemples de ce dépôt accompagnent le cours de systèmes d'exploitation présenté de 2011 à 2014 à l'université [Paris-Est Créteil](https://www.u-pec.fr/) et depuis 2016 à l'[ENSICAEN](https://www.ensicaen.fr/). Chacun est un programme court et complet qui montre un mécanisme d'un système POSIX.

Site : <https://alainlebret.com/os/fr/> (chaque exemple, décrit et avec son code).

### Démarrage rapide

```sh
git clone https://github.com/alainlebret/os.git
cd os
make -C exemplier             # construit tous les exemples en C
cd exemplier/process
./bin/fork_memory             # un processus, deux exécutions après fork()
```

Il faut un système de type Unix (Linux, macOS, ou Windows avec WSL), un compilateur C et `make`. Linux est la plateforme de référence : quelques exemples, signalés dans leur README, n'existent que sous Linux. Les exemples en Rust se construisent avec `cargo build` dans `exemplier-rust/`. Détails : [Pour commencer](docs/getting-started.fr.md).

### Contenu

| Dossier | Thème | Chapitre du cours |
|---------|-------|-------------------|
| [`exemplier/process`](exemplier/process/README.fr.md) | `fork()`, `exec()`, `wait()`, zombies et orphelins | Processus |
| [`exemplier/shell`](exemplier/shell/README.fr.md) | Scripts Bash | Complément |
| [`exemplier/files`](exemplier/files/README.fr.md) | Descripteurs, `open()`, `read()`, `write()`, `dup2()` | Fichiers et descripteurs |
| [`exemplier/interprocess`](exemplier/interprocess/README.fr.md) | Signaux, minuteries, tubes, files de messages, mémoire partagée | Signaux, Tubes, Files de messages, Mémoire partagée |
| [`exemplier/multiplexing`](exemplier/multiplexing/README.fr.md) | `select()`, `poll()` | Multiplexage |
| [`exemplier/threads`](exemplier/threads/README.fr.md) | Threads POSIX | Threads |
| [`exemplier/memory`](exemplier/memory/README.fr.md) | Organisation d'un processus en mémoire, `mmap()`, taille de page | Mémoire virtuelle |
| [`exemplier/synchronization`](exemplier/synchronization/README.fr.md) | Situations de compétition, mutex, sémaphores, variables de condition, verrous de fichiers | Synchronisation |
| [`exemplier/interprocess/sockets`](exemplier/interprocess/sockets/README.fr.md) | Clients et serveurs TCP et UDP | Sockets |
| [`exemplier/various`](exemplier/various/README.fr.md) | Autres exemples | -- |
| [`exemplier-rust`](exemplier-rust/README.fr.md) | Une partie des exemples, réécrits en Rust avec la crate `nix` | -- |

### Vérifications

À chaque envoi, l'intégration continue (GitHub Actions) :

- construit tous les exemples en C sous Ubuntu et sous macOS, puis exécute ceux qui se terminent seuls (liste dans [`exemplier/tests/examples.txt`](exemplier/tests/examples.txt)) ;
- les reconstruit et les exécute sous Linux avec AddressSanitizer et UBSan ;
- vérifie les exemples en Rust avec `cargo fmt` et Clippy, sans avertissement toléré ;
- vérifie les scripts shell avec ShellCheck.

### Licence, citation et contributions

Les exemples de code sont diffusés sous licence [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) (voir [`LICENSE`](LICENSE)). Pour les citer, utilisez [`CITATION.cff`](CITATION.cff) (bouton « Cite this repository » de GitHub) ou le DOI [10.5281/zenodo.25377771](https://doi.org/10.5281/zenodo.25377771), qui désigne toutes les versions archivées sur Zenodo. Pour signaler une erreur ou proposer un exemple, voir [`CONTRIBUTING.md`](CONTRIBUTING.md).

-----

## Operating Systems

The examples of this repository come with my operating systems course, taught from 2011 to 2014 at [Paris-Est Créteil University](https://www.u-pec.fr/) and since 2016 at [ENSICAEN](https://www.ensicaen.fr/). Each one is a short, complete program that shows one mechanism of a POSIX system.

Website: <https://alainlebret.com/os/> (every example, described and with its code).

### Quick start

```sh
git clone https://github.com/alainlebret/os.git
cd os
make -C exemplier             # builds every C example
cd exemplier/process
./bin/fork_memory             # one process, two executions after fork()
```

You need a Unix-like system (Linux, macOS, or Windows with WSL), a C compiler and `make`. Linux is the reference platform: a few examples, flagged in their README, exist on Linux only. The Rust examples build with `cargo build` in `exemplier-rust/`. Details: [Getting started](docs/getting-started.en.md).

### Contents

| Directory | Topic | Course chapter |
|-----------|-------|----------------|
| [`exemplier/process`](exemplier/process/README.md) | `fork()`, `exec()`, `wait()`, zombies and orphans | Processes |
| [`exemplier/shell`](exemplier/shell/README.md) | Bash scripts | Supplement |
| [`exemplier/files`](exemplier/files/README.md) | Descriptors, `open()`, `read()`, `write()`, `dup2()` | Files and descriptors |
| [`exemplier/interprocess`](exemplier/interprocess/README.md) | Signals, timers, pipes, message queues, shared memory | Signals, Pipes, Message queues, Shared memory |
| [`exemplier/multiplexing`](exemplier/multiplexing/README.md) | `select()`, `poll()` | I/O multiplexing |
| [`exemplier/threads`](exemplier/threads/README.md) | POSIX threads | Threads |
| [`exemplier/memory`](exemplier/memory/README.md) | Layout of a process in memory, `mmap()`, page size | Virtual memory |
| [`exemplier/synchronization`](exemplier/synchronization/README.md) | Race conditions, mutexes, semaphores, condition variables, file locks | Synchronization |
| [`exemplier/interprocess/sockets`](exemplier/interprocess/sockets/README.md) | TCP and UDP clients and servers | Sockets |
| [`exemplier/various`](exemplier/various/README.md) | Other examples | -- |
| [`exemplier-rust`](exemplier-rust/README.md) | Some of the examples, rewritten in Rust with the `nix` crate | -- |

### Checks

On every push, continuous integration (GitHub Actions):

- builds every C example on Ubuntu and macOS, then runs those that end by themselves (listed in [`exemplier/tests/examples.txt`](exemplier/tests/examples.txt));
- rebuilds and runs them on Linux with AddressSanitizer and UBSan;
- checks the Rust examples with `cargo fmt` and Clippy, warnings being errors;
- checks the shell scripts with ShellCheck.

### License, citation and contributions

The code examples are provided under the [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) license (see [`LICENSE`](LICENSE)). To cite them, use [`CITATION.cff`](CITATION.cff) (GitHub's "Cite this repository" button) or the DOI [10.5281/zenodo.25377771](https://doi.org/10.5281/zenodo.25377771), which covers every version archived on Zenodo. To report an error or suggest an example, see [`CONTRIBUTING.md`](CONTRIBUTING.md).
