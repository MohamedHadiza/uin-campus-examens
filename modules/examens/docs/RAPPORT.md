# RAPPORT DE PROJET : EXAMENS ET SURVEILLANCES

**Université Islamique au Niger – Bachelor 2**  
**Matière :** Programmation Orientée Objet en C++ moderne  
**Année universitaire :** 2026-2027  

**Membres de l'équipe :** Yacouba Halima, Haidara Fatoumata et Mohamed Hadiza

---

# 1. Introduction

## 1.1 Présentation du projet

L'organisation des examens nécessite une bonne gestion des salles, des épreuves, des étudiants et des surveillants. Effectuer ces opérations manuellement peut entraîner des erreurs, notamment des conflits d'horaires ou une mauvaise répartition des surveillances.

Pour répondre à ce problème, nous avons développé une application en C++ moderne permettant d'assister la scolarité dans la gestion des examens.

Le projet repose sur le socle UIN-Campus fourni dans le cadre du cours.

## 1.2 Objectifs du projet

Notre application vise principalement à :

- Gérer les salles et les sessions d'examens.
- Organiser les épreuves et les créneaux.
- Répartir les surveillants de manière équitable.
- Lire et exploiter des fichiers CSV.
- Détecter les erreurs et les conflits.

---

# 2. Analyse et conception

## 2.1 Les principales règles de gestion

Le programme doit respecter plusieurs règles :

- Une salle doit avoir une capacité strictement positive.
- Un créneau doit avoir une durée valide.
- Deux épreuves qui se chevauchent ne doivent pas être considérées comme compatibles.
- Un enseignant ne peut pas surveiller deux salles simultanément.
- La répartition des surveillances doit être aussi équitable que possible.
- Les fichiers incorrects doivent être signalés.

## 2.2 Architecture du programme

Le programme est organisé en trois couches :

1. **Domaine :** contient les classes et les règles de gestion.
2. **Services :** assure les traitements, notamment la répartition des surveillances et les opérations sur les fichiers CSV.
3. **Interface :** permet à l'utilisateur d'interagir avec l'application à travers un menu en mode texte.

Cette architecture facilite l'organisation du code et la séparation des responsabilités.

## 2.3 Les principales classes

| Classe | Rôle |
|---|---|
| `Creneau` | Gérer les dates et horaires des épreuves |
| `Salle` | Représenter les salles d'examen |
| `Session` | Représenter une session d'examens |
| `SessionNormale` | Gérer les sessions normales |
| `SessionRattrapage` | Gérer les sessions de rattrapage |
| `Epreuve` | Représenter les épreuves |
| `Place` | Représenter les places des étudiants |
| `AffectationSalle` | Gérer l'affectation des étudiants aux salles |
| `Convocation` | Représenter les convocations |
| `Surveillance` | Gérer les surveillances |
| `LecteurCsv` | Lire les fichiers CSV |

## 2.4 Gestion des erreurs

Pour assurer la fiabilité du programme, nous avons mis en place un système d'exceptions permettant de gérer différentes situations :

- `ErreurValidation` : valeur incorrecte.
- `ErreurIntrouvable` : élément inexistant.
- `ErreurConflit` : conflit entre deux affectations.
- `ErreurCapacite` : capacité insuffisante d'une salle.
- `ErreurInscription` : problème d'inscription.
- `ErreurFichier` : problème de lecture ou d'écriture d'un fichier.

---

# 3. Réalisation du projet

## 3.1 Organisation du travail

Le travail a été réparti entre les trois membres de l'équipe :

- **Halima :** développement des classes du domaine et gestion des exceptions.
- **Fatoumata :** développement des services, notamment la répartition des surveillances et les exports CSV.
- **Hadiza :** réalisation du menu, du programme de vérification et de la documentation.

Nous avons utilisé Git et GitHub pour collaborer, organiser les différentes branches et intégrer progressivement nos travaux.

## 3.2 Difficultés rencontrées

Au cours du développement, nous avons rencontré plusieurs difficultés :

- **L'intégration du socle :** son état initial nous a obligées à adapter notre organisation avant de pouvoir l'intégrer correctement.
- **Les erreurs de compilation :** certaines différences dans les noms de fichiers et les majuscules ont provoqué des erreurs sous Linux.
- **La synchronisation des branches :** des retards de mise à jour ont parfois empêché les membres de retrouver certains fichiers.
- **Les fonctionnalités inachevées :** certaines opérations prévues, notamment l'affectation des étudiants et la génération des convocations, n'ont pas pu être terminées.

Ces difficultés nous ont permis de mieux comprendre le travail collaboratif, la gestion des versions et l'intégration de plusieurs parties d'un même projet.

---

# 4. Tests et vérification

Nous avons développé un programme de vérification permettant de tester plusieurs fonctionnalités du projet.

Les tests portent notamment sur :

- Le calcul de la fin d'un créneau.
- La détection des chevauchements entre créneaux.
- Le refus des durées et heures invalides.
- La lecture et le découpage des fichiers CSV.
- La gestion des fichiers inexistants.

Nous avons également effectué des tests manuels du menu afin de vérifier le comportement du programme face aux saisies incorrectes et aux erreurs de données.

Pour lancer les vérifications, nous utilisons la commande suivante :

```bash
ctest --test-dir build/debug --output-on-failure
```

**Remarque :** les résultats définitifs doivent être confirmés avec la dernière version du programme.

---

# 5. Bilan du projet

## 5.1 Résultats obtenus

Ce projet nous a permis de mettre en pratique plusieurs notions de programmation orientée objet en C++ moderne, notamment :

- La création et l'organisation des classes.
- L'encapsulation et l'héritage.
- La gestion des exceptions.
- La lecture et l'écriture de fichiers.
- L'organisation d'un projet en plusieurs couches.
- Le travail collaboratif avec Git et GitHub.

## 5.2 Limites et perspectives

Certaines fonctionnalités n'ont pas été achevées dans le temps imparti, notamment l'affectation automatique des étudiants dans les salles et la génération des convocations.

Pour améliorer le projet, nous envisageons de :

- Terminer les fonctionnalités incomplètes.
- Améliorer la gestion et la sauvegarde des données.
- Ajouter davantage de tests.
- Rendre l'application plus complète et plus facile à utiliser.

---

# 6. Annexes

## Annexe 1 : Outils utilisés

| Outil | Utilisation |
|---|---|
| C++ | Développement de l'application |
| CMake | Compilation et gestion du projet |
| Git et GitHub | Gestion des versions et collaboration |
| VS Code | Édition et développement du code |
| Assistants IA | Explications, conseils et assistance au développement |

## Annexe 2 : Sources

- Socle UIN-Campus fourni par l'enseignant.
- Supports de cours de Programmation Orientée Objet en C++ moderne.
- Documentation officielle C++ et des outils utilisés, selon les ressources effectivement consultées.