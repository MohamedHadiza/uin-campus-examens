#pragma once

#include <filesystem>
#include <iosfwd>
#include <vector>

#include "uincampus/examens/service/Surveillance.hpp"

namespace uin::examens {

// Classe : ExportSurveillances
// Rôle : exporter les surveillances en CSV.
// Invariant : aucun, classe d'outils sans état.
class ExportSurveillances {
  public:
    ExportSurveillances() = delete;

    static void exporterCsv(std::ostream& sortie,
                            const std::vector<Surveillance>& surveillances);

    // TODO(C) : remplacer par ErreurExamens quand C le fournit.
    static void exporterCsvFichier(const std::filesystem::path& chemin,
                                   const std::vector<Surveillance>& surveillances);
};

} // namespace uin::examens