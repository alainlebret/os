<p align="center"><img src="figures/programmation-systeme.svg" alt="Processus de l'espace utilisateur et objets du noyau (fichier, tube, sémaphore, file de messages, socket, signal), reliés par leurs appels système / User-space processes and kernel objects, linked by their system calls" title="Programmation système POSIX / POSIX system programming" width="900"></p>

[![CI](https://github.com/alainlebret/os/actions/workflows/ci.yml/badge.svg)](https://github.com/alainlebret/os/actions/workflows/ci.yml)
[![Docs](https://github.com/alainlebret/os/actions/workflows/docs.yml/badge.svg)](https://alainlebret.github.io/os/)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://www.apache.org/licenses/LICENSE-2.0)

## Systèmes d'exploitation

Les exemples de ce dépôt accompagnent le cours de systèmes d'exploitation présenté de 2011 à 2014 à l'université [Paris-Est Créteil](https://www.u-pec.fr/) et depuis 2016 à l'[ENSICAEN](https://www.ensicaen.fr/).

Site : <https://alainlebret.github.io/os/fr/> (chaque exemple, décrit et avec son code).

- [`exemplier/`](exemplier/README.md) : les exemples en C (processus, shell, fichiers, mémoire, synchronisation, communication entre processus, sockets, multiplexage, threads). `make -C exemplier` les construit tous.
- [`exemplier-rust/`](exemplier-rust/README.md) : une partie de ces exemples en Rust. `cargo build` dans `exemplier-rust/` les construit tous.

Les exemples de code sont diffusés sous licence [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) (voir [`LICENSE`](LICENSE)).

-----

## Operating Systems

The examples of this repository come with my operating systems course, taught from 2011 to 2014 at [Paris-Est Créteil University](https://www.u-pec.fr/) and since 2016 at [ENSICAEN](https://www.ensicaen.fr/).

Website: <https://alainlebret.github.io/os/> (every example, described and with its code).

- [`exemplier/`](exemplier/README.md): the examples in C (processes, shell, files, memory, synchronization, interprocess communication, sockets, multiplexing, threads). `make -C exemplier` builds them all.
- [`exemplier-rust/`](exemplier-rust/README.md): some of these examples in Rust. `cargo build` in `exemplier-rust/` builds them all.

The code examples are provided under the [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) license (see [`LICENSE`](LICENSE)).
