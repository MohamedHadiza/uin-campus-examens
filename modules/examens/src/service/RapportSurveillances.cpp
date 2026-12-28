// modules/examens/src/service/RapportSurveillances.cpp
#include "uincampus/examens/service/RapportSurveillances.hpp"

#include <algorithm>
#include <map>
#include <ostream>
#include <string>
#include <vector>

namespace uin::examens {

void RapportSurveillances::generer(
    std::ostream& sortie,
    const std::vector<std::string>& tousLesEnseignants,
    const std::vector<Surveillance>& surveillances) {
    std::map<std::string, int> charges;
    for (const std::string& matricule : tousLesEnseignants) {
        charges[matricule] = 0;
    }
    for (const Surveillance& s : surveillances) {
        ++charges[s.matriculeEnseignant()];
    }

    int minCharge = 0;
    int maxCharge = 0;
    if (!charges.empty()) {
        auto [minIt, maxIt] = std::minmax_element(
            charges.begin(), charges.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        minCharge = minIt->second;
        maxCharge = maxIt->second;
    }

    sortie << "Rapport des surveillances\n";
    sortie << "Nombre total : " << surveillances.size() << '\n';
    sortie << "Ecart max de charge : " << (maxCharge - minCharge) << '\n';
    sortie << "Charge min / max : " << minCharge << " / " << maxCharge << "\n\n";

    sortie << "Par enseignant :\n";
    for (const auto& [matricule, nb] : charges) {
        sortie << "- " << matricule << " : " << nb << " surveillance(s)\n";
    }

    sortie << "\nDetail :\n";
    for (const Surveillance& s : surveillances) {
        sortie << "- " << s.matriculeEnseignant()
               << " surveille " << s.codeUe()
               << " en salle " << s.codeSalle()
               << " (" << s.creneau().date()
               << " " << s.creneau().heure_debut()
               << ", " << s.creneau().duree_minutes() << " min)\n";
    }
}

} // namespace uin::examens
