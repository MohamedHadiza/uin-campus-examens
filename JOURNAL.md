# Journal de bord : Examens et surveillances

Équipe : Halima, Fatoumata, Hadiza

## Suivi des étapes

| Étape | Contenu | Date prévue | État |
|---|---|---|---|
| Socle commun de l'équipe | Types partagés, exceptions, lecture CSV, contrat technique, projet qui compile | 15 déc. | en cours |
| Dossier de conception | Diagramme de classes et description des classes | 14 déc. | à faire |
| Version intermédiaire (v1.1) | Charger les données, créer une épreuve, affecter une salle, sauvegarder, recharger | 19 déc. | à faire |
| Remise finale (v2.0) | Projet complet, rapport, README | 30 déc. | à faire |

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
