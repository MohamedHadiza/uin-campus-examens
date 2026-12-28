#include "uincampus/examens/service/importer_donnees.hpp"
#include "uincampus/examens/common/exceptions/erreurs.hpp"
#include "uincampus/examens/common/lecteur_csv.hpp"
#include "uincampus/examens/domaine/session_normale.hpp"
#include "uincampus/examens/domaine/session_rattrapage.hpp"

#include <exception>
#include <memory>
#include <string>
#include <vector>

namespace uin::examens {
namespace {

std::vector<std::vector<std::string>> lignes(const std::string& chemin)
{
    std::vector<std::vector<std::string>> resultat;
    for (const auto& ligne : LecteurCsv::lireLignes(chemin)) {
        resultat.push_back(LecteurCsv::decouper(ligne));
    }
    return resultat;
}

void verifierColonnes(const std::vector<std::string>& ligne, std::size_t attendu,
                      const std::string& chemin)
{
    if (ligne.size() != attendu) {
        throw ErreurValidation("Ligne invalide dans " + chemin);
    }
}

int aEntier(const std::string& texte, const std::string& chemin)
{
    try {
        return std::stoi(texte);
    } catch (const std::exception&) {
        throw ErreurValidation("Nombre invalide dans " + chemin + " : " + texte);
    }
}

} // namespace

std::vector<std::unique_ptr<Session>> importerSessions(const std::string& chemin)
{
    std::vector<std::unique_ptr<Session>> sessions;
    for (const auto& ligne : lignes(chemin)) {
        if (ligne.empty())
            continue;
        verifierColonnes(ligne, 6, chemin);
        // id;type;libelle;date_debut;date_fin;delai
        if (ligne[1] == "normale") {
            sessions.push_back(std::make_unique<SessionNormale>(
                ligne[0], ligne[2], ligne[3], ligne[4], aEntier(ligne[5], chemin)));
        } else if (ligne[1] == "rattrapage") {
            sessions.push_back(std::make_unique<SessionRattrapage>(
                ligne[0], ligne[2], ligne[3], ligne[4], aEntier(ligne[5], chemin)));
        } else {
            throw ErreurValidation("Type de session inconnu dans " + chemin + " : " + ligne[1]);
        }
    }
    return sessions;
}

std::vector<Epreuve> importerEpreuves(const std::string& chemin)
{
    std::vector<Epreuve> epreuves;
    for (const auto& ligne : lignes(chemin)) {
        if (ligne.empty())
            continue;
        verifierColonnes(ligne, 6, chemin);
        // id;session;code_ue;date;heure;duree_min
        epreuves.emplace_back(ligne[0], ligne[1], ligne[2],
                              Creneau(ligne[3], ligne[4], aEntier(ligne[5], chemin)));
    }
    return epreuves;
}

std::vector<Salle> importerSalles(const std::string& chemin)
{
    std::vector<Salle> salles;
    for (const auto& ligne : lignes(chemin)) {
        if (ligne.empty())
            continue;
        verifierColonnes(ligne, 2, chemin);
        // code;capacite
        salles.emplace_back(ligne[0], aEntier(ligne[1], chemin));
    }
    return salles;
}

std::vector<std::string> importerEnseignants(const std::string& chemin)
{
    std::vector<std::string> enseignants;
    for (const auto& ligne : lignes(chemin)) {
        if (ligne.empty())
            continue;
        verifierColonnes(ligne, 3, chemin);
        // matricule;nom;prenom
        enseignants.push_back(ligne[0]);
    }
    return enseignants;
}

std::vector<Inscription> importerInscriptions(const std::string& chemin)
{
    std::vector<Inscription> inscriptions;
    for (const auto& ligne : lignes(chemin)) {
        if (ligne.empty())
            continue;
        verifierColonnes(ligne, 2, chemin);
        // code_ue;matricule
        inscriptions.push_back(Inscription{ligne[0], ligne[1]});
    }
    return inscriptions;
}

} // namespace uin::examens