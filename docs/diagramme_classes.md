# Diagramme de classes - Module Examens

```mermaid
classDiagram
class Personne{
<<abstract>>
-string matricule
-string nom
-string prenom
+getMatricule() string
+getNom() string
+getPrenom() string

}
class Etudiant
class Enseignant
Personne <|-- Etudiant
Personne <|-- Enseignant
class UE {
-string code
-string intitule
-int semestre
+getCode() string
+getIntitule() string
+getSemestre() int
}

class Inscription {
-string codeUE
-string matricule
}

Inscription ..> Etudiant : par matricule
Inscription ..> UE :  par code
class EtudiantService {
+ajouter(Etudiant e) void
+rechercher(string matricule) optional~Etudiant~
+importerCsv(string fichier) void
}

class EnseignantService {
+ajouter(Enseignant e) void
+rechercher(string matricule) optional~Enseignant~
+importerCsv(string fichier) void
}

class UEService {
+ajouter(UE ue) void
+rechercher(string code) optional~UE~
+importerCsv(string fichier) void
}

class InscriptionService {
+inscrire(string matricule, string codeUE) void
+estInscrit(string matricule, string codeUE) bool
+importerCsv(string fichier) void
}

EtudiantService ..> Etudiant : gere
EnseignantService ..> Enseignant : gere
UEService ..> UE : gere
InscriptionService ..> Inscription : gere
InscriptionService ..> EtudiantService : verifie etudiant
InscriptionService ..> UEService : verifie UE

class runtime_error {
<<std>>
}

class ErreurExamens
class ErreurValidation
class ErreurIntrouvable
class ErreurConflit
class ErreurCapacite
class ErreurInscription
class ErreurFichier

runtime_error <|--ErreurExamens
ErreurExamens  <|--ErreurValidation
ErreurExamens  <|--ErreurIntrouvable
ErreurExamens  <|--ErreurConflit
ErreurExamens  <|--ErreurCapacite
ErreurExamens  <|--ErreurInscription
ErreurExamens  <|--ErreurFichier

class Creneau {
-string date
-string heureDebut
-int dureeMinutes
+chevauche(Creneau autre) bool
}
note for Creneau "Deux creneaux adjacents (fin 10h, debut 10h) ne sont pas en conflit."

class LecteurCsv {
+lireLignes(string fichier) vector~string~
+decouper(string ligne) vector~string~
}
LecteurCsv ..> ErreurFichier : lance

class Session {
<<abstract>>
-string id 
-string libelle
-int semestre
-string dateDebut
-string dateFin
+getId() string
+getSemestre() int
}
class SessionNormale
class SessionRattrapage
Session <|-- SessionNormale
Session <|-- SessionRattrapage
-vector~Place~places

class Epreuve {
-string id
-string idSession
-string codeUE
-Creneau creneau
}
Epreuve *-- Creneau
Epreuve ..> UE : par code
Epreuve ..> Session : par id

class Salle {
-string code
-int capacite
}
class Place {
-string matricule
-int numero
}
class AffectationSalle {
-string idEpreuve
-string codeSalle
-vector~Place ~places
}
AffectationSalle *-- Place
AffectationSalle ..> Epreuve : par id
AffectationSalle ..> Salle : par code

class Surveillance {
-string idEpreuve
-string codeSalle
-string matriculeEnseignant
}
class AffectationSurveillant {
-vector~Surveillance~surveillances
}
AffectationSurveillant *-- Surveillance
Surveillance ..> Enseignant :  par matricule

class Convocation {
-string matricule
-string codeUE
- Creneau creneau
-string codeSalle
-int place
}
Convocation *-- Creneau

class SessionService
class ExamenService
class SalleService
class PlanningExamenService {
  +affecterSalles(string idEpreuve) void
  +verifierConflits(string idEpreuve) void
}
class SurveillanceService {
  +repartir(string idEpreuve, int nbParSalle) void
}
class ConvocationService {
  +convoquer(string matricule, string idEpreuve) Convocation
}

SessionService ..> Session : gere
ExamenService ..> Epreuve : gere
SalleService ..> Salle : gere
PlanningExamenService ..> AffectationSalle : produit
PlanningExamenService ..> InscriptionService : liste les inscrits
SurveillanceService ..> Surveillance : produit
ConvocationService ..> Convocation : produit
ConvocationService ..> InscriptionService : verifie inscription
ConvocationService ..> ErreurInscription : lance si non inscrit
Personne ..> ErreurValidation : lance si invalide
LecteurCsv ..> ErreurFichier : lance
```
