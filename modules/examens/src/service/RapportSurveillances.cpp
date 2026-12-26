#include "uincampus/examens/service/RapportSurveillances.hpp"

#include <map>
#include <ostream>
#include <string>

namespace uin::examens {

void RapportSurveillances::generer(std::ostream& sortie,
                                   const std::vector<Surveillance>& surveillances) {
    sortie << "Rapport des surveillances\n";
    sortie << "Nombre total de surveillances : " << surveillances.size() << "\n\n";

    std::map<std::string, int> parEnseignant;
    for (const Surveillance& surveillance : surveillances) {
        ++parEnseignant[surveillance.matriculeEnseignant()];
    }

    sortie << "Par enseignant :\n";
    for (const auto& [matricule, nombre] : parEnseignant) {
        sortie << "- " << matricule << " : " << nombre << " surveillance(s)\n";
    }

    sortie << "\nDetail :\n";
    for (const Surveillance& surveillance : surveillances) {
        sortie << "- " << surveillance.matriculeEnseignant()
               << " surveille " << surveillance.codeUe()
               << " en salle " << surveillance.codeSalle() << '\n';
    }
}

} // namespace uin::examens