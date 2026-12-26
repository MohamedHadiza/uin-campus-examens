// modules/examens/src/service/ExportSurveillances.cpp
#include "uincampus/examens/service/ExportSurveillances.hpp"

#include <filesystem>
#include <fstream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace uin::examens {

void ExportSurveillances::exporterCsv(
    std::ostream& sortie, const std::vector<Surveillance>& surveillances) {
    sortie << "matricule_enseignant;code_ue;salle;date;heure_debut;duree_min\n";
    for (const Surveillance& s : surveillances) {
        sortie << s.matriculeEnseignant() << ';'
               << s.codeUe() << ';'
               << s.codeSalle() << ';'
               << s.creneau().date() << ';'
               << s.creneau().heure_debut() << ';'
               << s.creneau().duree_minutes() << '\n';
    }
    if (!sortie.good()) {
        throw std::runtime_error("erreur lors de l'ecriture du CSV de surveillances");
    }
}

void ExportSurveillances::exporterCsvFichier(
    const std::filesystem::path& chemin,
    const std::vector<Surveillance>& surveillances) {
    const std::filesystem::path cheminTemp = chemin.string() + ".tmp";
    std::ofstream fichier(cheminTemp);
    if (!fichier) {
        throw std::runtime_error("impossible d'ouvrir le fichier CSV temporaire");
    }

    try {
        exporterCsv(fichier, surveillances);
        fichier.flush();
        if (!fichier.good()) {
            throw std::runtime_error("echec de finalisation du CSV");
        }
        fichier.close();
        std::filesystem::rename(cheminTemp, chemin);
    } catch (...) {
        fichier.close();
        std::error_code ec;
        std::filesystem::remove(cheminTemp, ec);
        throw;
    }
}

} // namespace uin::examens
