#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <random>
#include <set>
#include <sstream>

#include "uincampus/examens/common/exceptions/erreurs.hpp"
#include "uincampus/examens/domaine/epreuve.hpp"
#include "uincampus/examens/domaine/salle.hpp"
#include "uincampus/examens/service/ExportSurveillances.hpp"
#include "uincampus/examens/service/RepartiteurSurveillances.hpp"
#include "uincampus/examens/service/Surveillance.hpp"
#include "uincampus/examens/service/importer_donnees.hpp"
#include "uincampus/examens/domaine/session.hpp"


using namespace uin::examens;

namespace {

constexpr int nombreOptions = 9;
const std::string DOSSIER_IMPORT = "modules/examens/donnees/import/";
const std::string DOSSIER_EXPORT = "modules/examens/donnees/export/";

/// AJOUT : inscription d'un étudiant à une matière (code UE).
struct Inscription {
    std::string matricule;
    std::string nom;
    std::string filiere;
    std::string niveau;
    std::string codeUe;
};

/// Données en mémoire pendant l'exécution du programme.
struct Etat {
    std::vector<std::unique_ptr<Session>>sessions;
    std::vector<Epreuve> epreuves;
    std::vector<Salle> salles;
    std::vector<std::string> enseignants;
    std::vector<Surveillance> surveillances;
    std::vector<Inscription> inscriptions;
    std::set<std::string> dejaEntre;
};

/// Affiche le menu principal.
void afficherMenu() {
    std::cout << "\n=== Examens UIN ===\n"
              << "1. Importer les données\n"
              << "2. Créer une salle\n"
              << "3. Lister les salles\n"
              << "4. Répartir les surveillances\n"
              << "5. Exporter les surveillances\n"
              << "6. Afficher les surveillances\n"
              << "7. Importer les inscriptions étudiants\n"
              << "8. Contrôle d'accès anti-triche\n"
              << "9. Répartir les étudiants par salle\n"
              << "0. Quitter\n";
}

/// Lit le choix du menu. Redemande tant que la saisie est invalide.
/// Retourne false si l'entrée est terminée (Ctrl+D).
bool lireChoix(int& choix) {
    std::string ligne;
    while (true) {
        std::cout << "Votre choix : ";
        if (!std::getline(std::cin, ligne)) {
            return false;
        }
        try {
            choix = std::stoi(ligne);
        } catch (const std::exception&) {
            std::cout << "Saisie invalide : entrez un nombre.\n";
            continue;
        }
        if (choix >= 0 && choix <= nombreOptions) {
            return true;
        }
        std::cout << "Choix inexistant : entrez un nombre entre 0 et " << nombreOptions
                  << ".\n";
    }
}

/// Lit un texte non vide. Retourne false si l'entrée est terminée.
bool lireTexte(const std::string& invite, std::string& texte) {
    while (true) {
        std::cout << invite;
        if (!std::getline(std::cin, texte)) {
            return false;
        }
        if (!texte.empty()) {
            return true;
        }
        std::cout << "Ce champ ne peut pas être vide.\n";
    }
}

/// Lit un entier. Redemande tant que ce n'est pas un nombre.
/// Retourne false si l'entrée est terminée.
bool lireEntier(const std::string& invite, int& valeur) {
    std::string ligne;
    while (true) {
        std::cout << invite;
        if (!std::getline(std::cin, ligne)) {
            return false;
        }
        try {
            valeur = std::stoi(ligne);
            return true;
        } catch (const std::exception&) {
            std::cout << "Saisie invalide : entrez un nombre entier.\n";
        }
    }
}

/// Importe les fichiers du dossier d'import dans l'état.
/// Lance une exception si un fichier est illisible ou incohérent.
void importer(Etat& etat) {
    etat.sessions = importerSessions(DOSSIER_IMPORT + "sessions.csv");
    etat.epreuves = importerEpreuves(DOSSIER_IMPORT + "epreuves.csv");
    etat.salles = importerSalles(DOSSIER_IMPORT + "salles.csv");
    etat.enseignants = importerEnseignants(DOSSIER_IMPORT + "enseignants.csv");
    std::cout  <<etat.sessions.size()<<" sessions,"<< etat.epreuves.size() << " épreuves, " << etat.salles.size()
              << " salles, " << etat.enseignants.size() << " enseignants importés.\n";
}

/// Crée une salle en mémoire. Le menu vérifie le format ; c'est la classe Salle
/// qui refuse les valeurs invalides (capacité <= 0).
/// Retourne false si l'entrée est terminée.
bool creerSalle(Etat& etat) {
    std::string code;
    int capacite = 0;
    if (!lireTexte("Code de la salle : ", code) ||
        !lireEntier("Capacité : ", capacite)) {
        return false;
    }
    try {
        etat.salles.emplace_back(code, capacite);
        std::cout << "Salle créée.\n";
    } catch (const ErreurExamens& e) {
        std::cout << "Erreur : " << e.what() << '\n';
    }
    return true;
}

/// Affiche les salles.
void listerSalles(const Etat& etat) {
    if (etat.salles.empty()) {
        std::cout << "Aucune salle.\n";
        return;
    }
    for (const auto& salle : etat.salles) {
        std::cout << salle.code() << " : " << salle.capacite() << " places\n";
    }
}

/// Répartit les surveillances entre les enseignants (2 surveillants par salle).
void repartir(Etat& etat) {
    RepartiteurSurveillances repartiteur(2);
    std::vector<BesoinSurveillance> besoins;
    for (const Epreuve& epreuve : etat.epreuves) {
        for (const Salle& salle : etat.salles) {
            besoins.push_back({epreuve, salle});
        }
    }
    etat.surveillances = repartiteur.repartir(etat.enseignants, besoins);
    std::cout << etat.surveillances.size() << " surveillances réparties.\n";
}

/// Exporte les surveillances dans un fichier CSV.
void exporterSurveillances(const Etat& etat) {
    std::filesystem::create_directories(DOSSIER_EXPORT);
    const std::string chemin = DOSSIER_EXPORT + "surveillances.csv";
    std::ofstream sortie(chemin);
    if (!sortie) {
        throw ErreurFichier("Impossible d'écrire " + chemin);
    }
    ExportSurveillances::exporterCsv(sortie, etat.surveillances);
    std::cout << "Exporté dans " << chemin << '\n';
}

/// Affiche les surveillances à l'écran.
void afficher(const Etat& etat) {
    std::cout << "\n--- Surveillances ---\n";
    ExportSurveillances::exporterCsv(std::cout, etat.surveillances);
}

/// AJOUT : importe inscriptions.csv (matricule;nom;filiere;niveau;code_ue).
void importerInscriptions(Etat& etat) {
    const std::string chemin = DOSSIER_IMPORT + "inscriptions.csv";
    std::ifstream entree(chemin);
    if (!entree) {
        throw ErreurFichier("Impossible d'ouvrir " + chemin);
    }
    etat.inscriptions.clear();
    etat.dejaEntre.clear();
    std::string ligne;
    std::getline(entree, ligne);
    while (std::getline(entree, ligne)) {
        if (ligne.empty()) continue;
        std::stringstream ss(ligne);
        Inscription i;
        std::getline(ss, i.matricule, ';');
        std::getline(ss, i.nom, ';');
        std::getline(ss, i.filiere, ';');
        std::getline(ss, i.niveau, ';');
        std::getline(ss, i.codeUe, ';');
        etat.inscriptions.push_back(i);
    }
    std::cout << etat.inscriptions.size() << " inscriptions importées.\n";
}

/// AJOUT : contrôle d'accès. 1 matricule = 1 seule entrée par matière.
bool controlerAcces(Etat& etat) {
    std::string matricule, codeUe;
    if (!lireTexte("Matricule : ", matricule) ||
        !lireTexte("Code UE (matière, ex MATH101) : ", codeUe)) {
        return false;
    }
    const std::string cle = matricule + "|" + codeUe;
    if (etat.dejaEntre.count(cle)) {
        std::cout << "ACCES REFUSE - Déjà entré (anti-triche)\n";
        return true;
    }
    for (const auto& i : etat.inscriptions) {
        if (i.matricule == matricule && i.codeUe == codeUe) {
            etat.dejaEntre.insert(cle);
            std::cout << "ACCES AUTORISE - " << i.nom << ", "
                      << i.filiere << ", " << i.niveau << "\n";
            return true;
        }
    }
    std::cout << "ACCES REFUSE - Non inscrit à " << codeUe << "\n";
    return true;
}

/// AJOUT : nombre d'étudiants par matière, répartis selon la capacité des salles, ordre mélangé.
bool repartirEtudiants(Etat& etat) {
    std::string codeUe;
    if (!lireTexte("Code UE (matière, ex MATH101) : ", codeUe)) {
        return false;
    }
    std::vector<Inscription> presents;
    for (const auto& i : etat.inscriptions) {
        if (i.codeUe == codeUe) presents.push_back(i);
    }
    std::cout << codeUe << " : " << presents.size() << " étudiants\n";
    if (etat.salles.empty()) {
        std::cout << "Aucune salle. Importe ou crée des salles d'abord.\n";
        return true;
    }
    std::shuffle(presents.begin(), presents.end(),
                 std::mt19937{std::random_device{}()});
    std::size_t index = 0;
    for (const auto& salle : etat.salles) {
        if (index >= presents.size()) break;
        int places = salle.capacite();
        std::cout << "\n" << salle.code() << " (" << places << " places) :\n";
        for (int place = 1; place <= places && index < presents.size(); ++place, ++index) {
            const auto& i = presents[index];
            std::cout << "  Place " << place << " : " << i.matricule << " "
                      << i.nom << " (" << i.filiere << ", " << i.niveau << ")\n";
        }
    }
    if (index < presents.size()) {
        std::cout << "\nATTENTION : " << (presents.size() - index)
                  << " étudiants sans salle, capacité insuffisante.\n";
    }
    return true;
}

}  // namespace

int main() {
    Etat etat;

    // Chargement automatique : fichiers absents = démarrage vide,
    // fichiers incorrects = message et arrêt (code 1), sans rien écraser.
    if (std::filesystem::exists(DOSSIER_IMPORT + "epreuves.csv")) {
        try {
            importer(etat);
        } catch (const std::exception& e) {
            std::cout << "Erreur au chargement : " << e.what() << '\n';
            return 1;
        }
    } else {
        std::cout << "Aucune donnée à charger : démarrage à vide.\n";
    }

    int codeRetour = 0;
    int choix = -1;
    do {
        afficherMenu();
        if (!lireChoix(choix)) {
            std::cout << "\nFin de la saisie, arrêt du programme.\n";
            codeRetour = 2;
            break;
        }
        try {
            switch (choix) {
                case 1: importer(etat); break;
                case 2:
                    if (!creerSalle(etat)) {
                        std::cout << "\nFin de la saisie, arrêt du programme.\n";
                        codeRetour = 2;
                        choix = 0;
                    }
                    break;
                case 3: listerSalles(etat); break;
                case 4: repartir(etat); break;
                case 5: exporterSurveillances(etat); break;
                case 6: afficher(etat); break;
                case 7: importerInscriptions(etat); break;
                case 8:
                    if (!controlerAcces(etat)) {
                        std::cout << "\nFin de la saisie, arrêt du programme.\n";
                        codeRetour = 2;
                        choix = 0;
                    }
                    break;
                case 9:
                    if (!repartirEtudiants(etat)) {
                        std::cout << "\nFin de la saisie, arrêt du programme.\n";
                        codeRetour = 2;
                        choix = 0;
                    }
                    break;
                case 0: std::cout << "Au revoir.\n"; break;
                default: break;
            }
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << '\n';
        }
    } while (choix != 0);

    return codeRetour;
}