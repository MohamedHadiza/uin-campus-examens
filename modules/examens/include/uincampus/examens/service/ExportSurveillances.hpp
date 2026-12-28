// modules/examens/include/uincampus/examens/service/ExportSurveillances.hpp
#pragma once

#include <filesystem>
#include <iosfwd>
#include <vector>

#include "uincampus/examens/service/Surveillance.hpp"

namespace uin::examens {

// Classe : ExportSurveillances
// Rôle : exporte le planning des surveillances au format CSV (séparateur ';', EF-C06).
// Invariant : en cas d'erreur d'écriture, une exception est levée sans laisser de fichier tronqué.
class ExportSurveillances {
  public:
    static void exporterCsv(std::ostream& sortie,
                            const std::vector<Surveillance>& surveillances);

    static void exporterCsvFichier(const std::filesystem::path& chemin,
                                 const std::vector<Surveillance>& surveillances);
};

} // namespace uin::examens
