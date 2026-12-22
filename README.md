# UIN-Campus : Examens et surveillances

Application console en C++ moderne pour organiser les examens d'un établissement
universitaire : sessions, épreuves, affectation des salles, répartition des
étudiants, surveillances, convocations et plannings, avec import et export CSV.

Projet intégrateur de Programmation Orientée Objet en C++ (sujet 5),
Université Islamique du Niger, année universitaire 2026-2027.

## Socle UIN-Campus

Le projet s'appuie sur le socle UIN-Campus, intégré au dépôt. Ses classes (étudiants,
enseignants, UE) sont utilisées telles quelles, sans modification. Notre module les
utilise par identifiant (matricule, code d'UE).

## Équipe

- Halima : couche Domaine (classes et règles métier)
- Fatoumata : couche Services (fichiers CSV, répartition des surveillances, rapports)
- Hadiza : couche Application et qualité (menu, exceptions, programme de vérification)

## Prérequis

- CMake 3.20 ou plus
- GCC 14 ou plus (C++23), ou Clang 18 ou plus

## Construction

    cmake --preset debug
    cmake --build --preset debug

Le preset debug active les sanitizers. Le preset release construit sans.

## Utilisation

    ./build/debug/modules/examens/uin-examens

## Vérification

    ctest --preset debug

## Organisation du dépôt

    app/, include/, src/      socle UIN-Campus (non modifié)
    modules/examens/          notre module
        app/                  point d'entrée : le menu console
        include/              en-têtes du module
        src/                  implémentation du module
        tests/                programme de vérification
        donnees/              jeux de données d'exemple (CSV)
    docs/                     conception, diagramme de classes, rapport
    build/                    fichiers de compilation (non versionnés)

Le socle n'est pas modifié : tout notre code est dans modules/examens/.

## Documentation

- Dossier de conception : docs/conception.md
- Journal de bord : JOURNAL.md

## État du projet

En cours de réalisation. Les fonctionnalités réalisées et les limites connues
seront précisées avant la remise du 30 décembre 2026.