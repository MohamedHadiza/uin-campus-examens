// modules/examens/include/uincampus/examens/service/RapportSurveillances.hpp
#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "uincampus/examens/service/Surveillance.hpp"

namespace uin::examens {

// Classe : RapportSurveillances
// Rôle : produit le rapport texte de charge et d'équité des surveillances (EF-C09).
// Invariant : aucune modification des données d'entrée ni de l'état appelant.
class RapportSurveillances {
  public:
    static void generer(std::ostream& sortie,
                        const std::vector<std::string>& tousLesEnseignants,
                        const std::vector<Surveillance>& surveillances);
};

} // namespace uin::examens
