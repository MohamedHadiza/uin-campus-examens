#include "uincampus/examens/service/ExportSurveillances.hpp"

#include <fstream>
#include <ostream>
#include <stdexcept>

namespace uin::examens {

void ExportSurveillances::exporterCsv(std::ostream& sortie,
                                      const std::vector<Surveillance>& surveillances) {
    sortie << "matricule_enseignant;code_ue;code_salle\n";

    for (const Surveillance& surveillance : surveillances) {
        sortie << surveillance.matriculeEnseignant() << ';'
               << surveillance.codeUe() << ';'
               << surveillance.codeSalle() << '\n';
    }
}

void ExportSurveillances::exporterCsvFichier(const std::filesystem::path& chemin,
                                             const std::vector<Surveillance>& surveillances) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::invalid_argument("impossible d'ouvrir le fichier CSV");
    }
    exporterCsv(fichier, surveillances);
}

} // namespace uin::examens