# Journal de bord : Examens et surveillances

Équipe : Halima, Fatoumata, Hadiza

## Suivi des étapes

| Étape | Contenu | État |
|---|---|---|
| Intégration du socle UIN-Campus | Le socle est intégré au dépôt, ses classes sont utilisées sans modification | fait |
| Répartition du travail par couche | Domaine, Services, Application et qualité | fait |
| Dossier de conception | Diagramme de classes à reprendre avec les classes du socle | à refaire |
| Version intermédiaire (v1.1) | Charger les données, créer une épreuve, affecter une salle, sauvegarder, recharger | à faire |
| Remise finale (v2.0) | Projet complet, rapport | à faire |
## Point du 12 déc.

**Travail réalisé**
- Nous avons tenté d'intégrer le socle UIN-Campus à notre projet. Difficulté : le socle
  n'était pas terminé, et nous avons toutes la même copie de ce travail inachevé.
  Plutôt que d'intégrer un socle incomplet, avec des erreurs, ou de devoir le modifier
  après l'intégration, nous avons choisi de développer le projet de façon autonome,
  avec nos propres classes Etudiant, Enseignant et UE.
- Le travail est réparti par domaine : gestion académique, examens et salles,
  surveillances et documents.
- Hadiza : dépôt GitHub créé (privé), avec invitations envoyées à Halima et Fatoumata.
- Hadiza : arborescence, CMake et premier programme. Le projet compile (GCC 14.2,
  CMake 3.28) et le programme de vérification affiche OK.
- Hadiza : branches main et develop envoyées sur GitHub.

**Décisions**
- Trois couches : Interface, Service, Domaine, plus un dossier common pour les
  éléments partagés.
- Fusion dans develop au moins tous les 3 jours, après relecture par un autre membre.
- Le socle commun doit être validé par les trois membres d'ici le 15 décembre.

## Point du 13 déc.

**Travail réalisé**
- Le README et le journal de bord sont ajoutés au dépôt, sur la branche develop.
- Chaque membre dispose de sa branche de travail 
- Répartition du socle commun : exceptions communes et lecture CSV (Halima),
  Creneau et types partagés (Fatoumata), contrat technique (Hadiza).


**Décisions**
- Chaque membre travaille sur sa propre branche et fusionne dans develop après
  relecture par une autre membre.
- Le contrat technique doit être validé par les trois membres avant le soir du 14
  décembre, pour que chacune puisse coder sa partie du socle commun.

**Prochain point (15 déc.)**
- Socle commun validé et fusionné dans develop
- Diagramme de classes

## Point du 18 déc.

**Travail réalisé**
- Halima : diagramme de classes de toute l'équipe écrit en Mermaid et envoyé le 13 déc. sur la branche YACOUBA (docs/diagramme_classes.md). Il contient les classes académiques (Personne abstraite, Etudiant, Enseignant, UE, Inscription), les services (EtudiantService, EnseignantService, UEService, InscriptionService), les exceptions communes (ErreurExamens et ses six classes filles), Creneau, LecteurCsv, et un brouillon des parties de Fatoumata et Hadiza à faire valider.

**Difficultés**
- Halima : fautes de nommage dans le diagramme (majuscules, espaces manquants, « ; » au lieu de « : ») qui créaient des classes fantômes. Solution : vérification avec grep, correction avec sed. L'extension Mermaid de VS Code n'a pas pu s'installer (erreur ETIMEDOUT) : le dessin est vérifié sur GitHub.

**Décisions**
- Halima : Personne est abstraite avec un destructeur virtuel, car Etudiant et Enseignant partagent matricule, nom et prénom.
- Halima : liens par identifiant (matricule, code d'UE) et non par objet, pour éviter les copies et simplifier le CSV.
- Halima : ajout proposé d'un UEService, absent du cahier, parce que personne ne gérait les UE.
- Halima : std::optional pour une recherche sans résultat, exception pour une règle violée.

## Point du 22 déc.

**Travail réalisé**
- Le socle UIN-Campus est finalement intégré au projet. Nous utilisons ses classes
  plutôt que d'en écrire de nouvelles.
  Essai de fusion de develop dans main : aucun conflit. La fusion définitive aura lieu le 28 décembre, après les tests.

**Décisions**
- Nous avons changé de plan : le projet n'est plus autonome, il s'appuie sur le socle
  intégré, qui reste inchangé.
- Nous avons aussi changé la répartition du travail : elle se fait désormais par couche
  (Domaine, Services, Application et qualité) et non plus par domaine fonctionnel.
  Le contrat technique est supprimé, car cette répartition est plus simple à coordonner.

<<<<<<< HEAD
- Halima : réorganisation des fichiers du domaine (`creneau.cpp`, `salle.cpp`, `session.cpp`, `session_normale.cpp`, `session_rattrapage.cpp`) dans `modules/examens/src/domaine/`.
- Halima : alignement de tous les `#include` du domaine (y compris `lecteur_csv.cpp`, `session_normale.hpp` et `session_rattrapage.hpp`) sur `uincampus/examens/...`.
- Halima : implémentation de la classe `Epreuve` (`epreuve.hpp` et `epreuve.cpp`) avec `id`, `idSession`, `codeUE`, composition avec `Creneau` et validation via `ErreurValidation`. Compilation vérifiée à 100 % avec `cmake --build build`.

## Point du 23 déc.

**Travail réalisé**
- Halima : ouverture et fusion de la Pull Request #3 (`YACOUBA` -> `develop`) sans conflit. Synchronisation locale de `develop` et vérification du build (`cmake --build build` à 100 %).
- Halima : ajout de `Place` (`place.hpp`, `place.cpp`) et `AffectationSalle` (`affectation_salle.hpp`, `affectation_salle.cpp`) dans le domaine, compilation CMake vérifiée à 100 % et fusion dans `develop`.
=======

## Point du 23 déc.

**Travail réalisé**
- Fatoumata : Convocation.hpp et Convocation.cpp créés dans service, en utilisant Creneau du membre A (domaine/creneau.hpp). Convocation contient matricule, code UE, créneau, code salle et place, et refuse les valeurs vides et place <= 0.

**Difficultés**
- Fatoumata : Fichier d'erreur du membre C pas encore disponible. J'ai mis `std::invalid_argument` en attendant, à remplacer quand C le fournit.

**Décisions**
- Fatoumata : Utiliser le vrai type `Creneau` de A, avec un grand C, au lieu d'écrire la date en simple texte.
  
## Point du 24 déc.

**Travail réalisé**
- Fatoumata : Surveillance.hpp et Surveillance.cpp créés dans service, en utilisant Creneau du membre A (domaine/creneau.hpp). Surveillance contient matricule enseignant, code UE, créneau et code salle, et refuse les valeurs vides.

**Difficultés**
- Fatoumata : Fichier d'erreur du membre C toujours pas disponible. J'ai gardé `std::invalid_argument` en attendant.

**Décisions**
- Fatoumata : Même structure que Convocation, mais sans place pour l'enseignant.
## Point du 26 déc.

**Travail réalisé**
- Fatoumata (membre B) : Correction de ma partie selon le cahier des charges. Surveillance.hpp/.cpp, RepartiteurSurveillances.hpp/.cpp et Convocation.hpp/.cpp placés dans modules/examens/include/uincampus/examens/ et modules/examens/src/.
- Fatoumata : RepartiteurSurveillances conforme à EXA-03 : nombre de surveillants par salle paramétrable (défaut 2), répartition gloutonne au moins chargé disponible, refus si un enseignant est déjà sur un créneau qui se chevauche, refus explicite si la répartition est impossible.
- Fatoumata : Export CSV de ma partie préparé : planning_surveillants.csv et convocations.csv dans modules/examens/donnees/. Dossier donnees/ vérifié.

**Difficultés**
- Fatoumata : Au début, fichiers créés sans le cahier des charges sous les yeux (ImportSurveillances, ExportSurveillances, RapportSurveillances). Supprimés après correction, car l'import CSV est la partie du membre C (DepotCsv), et moi je suis chargée de l'export.
- Fatoumata : Créneau pas encore mis dans les CSV, en attente de comment le membre A affiche un Creneau.
- Fatoumata : Fichier d'erreur du membre C toujours pas disponible, std::invalid_argument gardé en attendant.
- Fatoumata : main.cpp du module examens pas encore disponible, en attente pour brancher la création réelle des CSV dans donnees/.

**Décisions**
- Fatoumata : Respecter exactement l'arborescence du cahier des charges pour mes fichiers, et garder les includes de A en domaine/ tant que A ne déplace pas ses fichiers.
- Fatoumata : Avancer étape par étape, deux fichiers par deux fichiers.
## Point du 26 déc.
**Modifications par fichier**
  - Fatoumata : `Surveillance.hpp` / `Surveillance.cpp` — Alignement des inclusions sur `uincampus/examens/service/Surveillance.hpp`, ajout d'un contrôle des champs CSV (rejet des chaînes vides et des caractères `;`, `\n`, `\r`), conservation de l'opérateur d'égalité par défaut et mise à jour des invariants.
  - Fatoumata : `Convocation.hpp` / `Convocation.cpp` — Harmonisation avec le modèle étudiant (`matriculeEtudiant`, `nomEtudiant`, `codeUe`, `creneau`, `codeSalle`, `place`), validation `place > 0` et rejet des caractères interdits, ajout de `exporterCsv` (séparateur `;`).
  - Fatoumata : `RepartiteurSurveillances.hpp` / `RepartiteurSurveillances.cpp` — Constructeur `explicit` avec défaut à 2 surveillants par salle, répartition gloutonne sans chevauchement de créneau ni doublon dans la même salle, réservation mémoire et absence de mutation en cas d'échec.
  - Fatoumata : `RapportSurveillances.hpp` / `RapportSurveillances.cpp` — Prise en compte de la liste complète des enseignants (y compris ceux à 0 surveillance), calcul des charges min/max et de l'écart maximal, affichage du détail par surveillance.
  - Fatoumata : `ExportSurveillances.hpp` / `ExportSurveillances.cpp` — Suppression de l'espace parasite en début de nom sur les fichiers d'export, ajout des en-têtes manquants (`<filesystem>`, `<vector>`), colonnes CSV complètes (`;`), vérification de l'état du flux et écriture via fichier temporaire + renommage.
  - Fatoumata : `CMakeLists.txt` / `JOURNAL.md` — Mise à jour des références d'export sans espace et consignation de l'audit/intégration de la partie membre B.

**Difficultés**
  - Fatoumata : Espaces initiaux sur `ExportSurveillances.cpp` puis `ExportSurveillances.hpp` ayant provoqué des erreurs `fatal error` d'inclusion sous Ninja, ainsi que l'attente de standardisation des exceptions métier du membre C (`std::invalid_argument` / `std::runtime_error` provisoires).

**Décisions**
  - Fatoumata : Finaliser l'enregistrement des fichiers d'export renommés, vérifier `target_include_directories` dans `CMakeLists.txt`, relancer le build debug et compléter `verifier()` dans `verification.cpp` avec les cas de test de la partie B.

  
