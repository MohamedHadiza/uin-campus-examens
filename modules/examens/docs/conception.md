# Dossier de conception : Examens et surveillances

## 1. Périmètre

Sujet 5 du projet intégrateur. L'application console planifie des épreuves d'examen :
elle gère des salles, des sessions (normale ou rattrapage) et des épreuves, répartit les
étudiants dans les salles, répartit les surveillants de façon équitable et produit les
convocations et les plannings, avec import et export en CSV.

Réalisé : classes du domaine (créneaux, salles, sessions, épreuves, places, affectations,
convocations, surveillances), exceptions du module, lecture de fichiers CSV, import des
données, répartition des surveillances, export CSV, menu console avec saisie contrôlée,
programme de vérification de 10 cas.


## 2. Architecture

Le projet s'appuie sur le socle UIN-Campus, intégré au dépôt. Notre code est dans
`modules/examens/`, en trois couches :

- **Domaine** : classes et règles métier (`Creneau`, `Salle`, `Session`, `Epreuve`,
  `Place`, `AffectationSalle`, `Convocation`, `Surveillance`).
- **Services** : import des données, affectation des étudiants, répartition des
  surveillances, export CSV, lecture de fichiers (`LecteurCsv`).
- **Interface** : le menu console (`app/main.cpp`). Il lit la saisie, appelle les
  services et affiche les résultats ou les erreurs. Il ne contient aucune règle métier.

Les dépendances vont de l'interface vers les services, puis vers le domaine. Tout le code
du module est dans l'espace de noms `uin::examens`.

## 3. Diagramme de classes

Voir `docs/diagramme_classes.md`.

## 4. Classes principales

| Classe | Responsabilité | Invariant |
|---|---|---|
| `Creneau` | Un créneau d'épreuve : date, heure de début, durée | Date et heure (HH:MM) valides, durée strictement positive, fin = début + durée |
| `Salle` | Une salle d'examen identifiée par son code | Code non vide, capacité strictement positive |
| `Session` (abstraite), `SessionNormale`, `SessionRattrapage` | Une session d'examens ; deux types qui partagent la même base | Identifiant et libellé non vides, date de début avant la date de fin, délai de convocation non négatif |
| `Epreuve` | Une épreuve d'une UE à un créneau donné | Champs obligatoires non vides |
| `Place` | La place d'un étudiant dans une salle | Matricule non vide, numéro strictement positif |
| `AffectationSalle` | Les étudiants placés dans une salle pour une épreuve | Identifiants non vides, effectif inférieur ou égal à la capacité |
| `Convocation` | L'avis envoyé à un étudiant : épreuve, salle, place | Matricule, UE et salle non vides, place strictement positive |
| `Surveillance` | Un enseignant surveille une salle pour une épreuve | Identifiant d'épreuve, code de salle et matricule non vides |
| `LecteurCsv` | Lit un fichier CSV (séparateur point-virgule) | Un fichier illisible lance `ErreurFichier` ; jamais de données partielles |

Chaque classe a un commentaire au-dessus de sa déclaration qui énonce son rôle et son
invariant. Les constructeurs refusent toute valeur invalide : aucun objet invalide ne
peut exister.

## 5. Hiérarchie et représentation des relations

- **Hiérarchie** : `Session` est une classe de base abstraite, avec `SessionNormale` et
  `SessionRattrapage` comme classes dérivées, car les deux types de session partagent des
  attributs et se distinguent par leurs règles propres.
- **Relations par identifiant** : une épreuve garde le code de l'UE, une affectation garde
  des matricules, une surveillance garde le matricule de l'enseignant, jamais l'objet du
  socle. Notre module ne dépend ainsi pas de la façon dont le socle range ses objets, et
  le socle n'a pas à être modifié.

## 6. Gestion des erreurs

Les exceptions du module dérivent de `ErreurExamens`, elle-même dérivée de `uin::ErreurUIN`
(socle) :

| Exception | Quand elle est lancée |
|---|---|
| `ErreurValidation` | Valeur invalide ou hors limites |
| `ErreurIntrouvable` | Élément absent |
| `ErreurConflit` | Conflit d'horaire ou d'affectation |
| `ErreurCapacite` | Salle trop petite |
| `ErreurInscription` | Étudiant non inscrit à l'UE |
| `ErreurFichier` | Fichier illisible, absent ou corrompu |

Le menu attrape ces exceptions et affiche leur message. Une opération qui échoue ne
modifie pas l'état. 

## 7. Persistance

Les données sont lues en CSV, séparateur point-virgule. Un fichier invalide est refusé avec
un message qui indique le fichier, la ligne et la cause, sans chargement partiel.

| Fichier |       |
|---|---|
| `donnees/import/salles.csv` |      |
| `donnees/import/enseignants.csv` |  |
| `donnees/import/epreuves.csv` |  |
| `donnees/import/session.csv` |  |
| `donnees/export/convocations.csv` |  |
| `donnees/export/surveillances.csv` |  |

## 8. Stratégie de test

Un programme de vérification (`modules/examens/tests/verification.cpp`) exécute dix cas et
affiche OK ou ECHEC pour chacun : cas nominaux et limites (créneaux adjacents, dates
différentes), cas d'erreur (durée nulle, heure invalide, fichier absent) et un aller-retour
par fichier. Il se lance avec `ctest --test-dir build/debug --output-on-failure`. Le menu est
vérifié à la main : saisie invalide redemandée, fin d'entrée gérée avec le code de retour 2.


## 10. Répartition du travail

- Halima : couche Domaine (classes et règles métier) et exceptions du module
- Fatoumata : couche Services (import, répartition des surveillances, exports)
- Hadiza : couche Application et qualité (menu, programme de vérification, documentation)