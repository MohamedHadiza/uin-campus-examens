#include "uincampus/examens/common/lecteur_csv.hpp"

#include <fstream>

#include "uincampus/examens/common/exceptions/erreurs.hpp"

namespace uin::examens {

std::vector<std::string> LecteurCsv::lireLignes(const std::string& fichier) {
    std::ifstream entree(fichier);
    if (!entree) {
        throw ErreurFichier(fichier + " : impossible d'ouvrir le fichier");
    }
    std::vector<std::string> lignes;
    std::string ligne;
    while (std::getline(entree, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (!ligne.empty()) {
            lignes.push_back(ligne);
        }
    }
    return lignes;
}

std::vector<std::string> LecteurCsv::decouper(const std::string& ligne) {
    std::vector<std::string> champs;
    std::string champ;
    for (const char c : ligne) {
        if (c == ';') {
            champs.push_back(champ);
            champ.clear();
        } else {
            champ += c;
        }
    }
    champs.push_back(champ);
    return champs;
}

}  // namespace uin::examens
