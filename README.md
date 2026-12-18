# UIN-Campus : Examens et surveillances

Application console en C++ moderne pour organiser les examens d'un établissement
universitaire : sessions, épreuves, affectation des salles, répartition des
étudiants, surveillances, convocations et plannings, avec import et export CSV.

Projet intégrateur de Programmation Orientée Objet en C++ (sujet 5),
Université Islamique du Niger, année universitaire 2026-2027.

## Équipe

- Halima : gestion académique (étudiants, enseignants, UE, inscriptions)
- Fatoumata : examens et salles (sessions, épreuves, salles, conflits)
- Hadiza : surveillances et documents (surveillances, convocations, exports)

## Prérequis

- CMake 3.20 ou plus
- GCC 14 ou plus (C++23), ou Clang 18 ou plus

## Construction

    cmake -B build
    cmake --build build

## Utilisation

    ./build/uin-examens

## Vérification

    ./build/verification

Le programme exécute les cas de vérification et affiche OK ou ECHEC pour chacun.

## Organisation du dépôt

    include/    en-têtes (.hpp) : common, domaine, service, interface
    src/        implémentations (.cpp) et main.cpp
    data/       fichiers CSV : import (exemples) et export (générés)
    docs/       conception, diagramme de classes, rapport
    tests/      programme de vérification

Architecture en trois couches : Interface, Service, Domaine.
Le dossier common contient le socle commun de l'équipe (types partagés,
exceptions, lecture CSV).

## Documentation

- Journal de bord : JOURNAL.md
- Contrat technique commun : CONTRAT_TECHNIQUE.md

## État du projet

En cours de réalisation. Les fonctionnalités réalisées et les limites connues
seront précisées avant la remise du 30 décembre 2026.
