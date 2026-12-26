#pragma once

#include <iosfwd>
#include <vector>

#include "uincampus/examens/service/Surveillance.hpp"

namespace uin::examens {

// Classe : RapportSurveillances
// Rôle : produire un rapport texte des surveillances.
// Invariant : aucun, classe d'outils sans état.
class RapportSurveillances {
  public:
    RapportSurveillances() = delete;

    static void generer(std::ostream& sortie,
                        const std::vector<Surveillance>& surveillances);
};

} // namespace uin::examens