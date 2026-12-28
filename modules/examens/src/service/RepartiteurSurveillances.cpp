// modules/examens/src/service/RepartiteurSurveillances.cpp
#include "uincampus/examens/service/RepartiteurSurveillances.hpp"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace uin::examens {

RepartiteurSurveillances::RepartiteurSurveillances(int surveillantsParSalle)
    : surveillantsParSalle_(surveillantsParSalle) {
    if (surveillantsParSalle_ <= 0) {
        throw std::invalid_argument("nombre de surveillants par salle invalide");
    }
}

int RepartiteurSurveillances::surveillantsParSalle() const noexcept {
    return surveillantsParSalle_;
}

std::vector<Surveillance> RepartiteurSurveillances::repartir(
    const std::vector<std::string>& matriculesEnseignants,
    const std::vector<BesoinSurveillance>& besoins) const {
    if (matriculesEnseignants.empty() && !besoins.empty()) {
        throw std::runtime_error("repartition impossible : aucun enseignant");
    }

    std::vector<Surveillance> resultat;
    resultat.reserve(besoins.size() * static_cast<std::size_t>(surveillantsParSalle_));

    std::map<std::string, int> charge;
    for (const std::string& m : matriculesEnseignants) {
        charge[m] = 0;
    }

    for (const BesoinSurveillance& besoin : besoins) {
        const std::string& codeUe = besoin.epreuve.getCodeUE();
        const std::string& codeSalle = besoin.salle.code();
        const Creneau& creneau = besoin.epreuve.getCreneau();

        std::vector<std::string> affectesSalle;
        affectesSalle.reserve(static_cast<std::size_t>(surveillantsParSalle_));

        for (int i = 0; i < surveillantsParSalle_; ++i) {
            const std::string* meilleur = nullptr;

            for (const std::string& candidat : matriculesEnseignants) {
                const bool dejaDansSalle =
                    std::find(affectesSalle.begin(), affectesSalle.end(), candidat) !=
                    affectesSalle.end();
                if (dejaDansSalle) {
                    continue;
                }

                bool occupe = false;
                for (const Surveillance& s : resultat) {
                    if (s.matriculeEnseignant() == candidat &&
                        s.creneau().chevauche(creneau)) {
                        occupe = true;
                        break;
                    }
                }
                if (occupe) {
                    continue;
                }

                if (meilleur == nullptr || charge[candidat] < charge[*meilleur]) {
                    meilleur = &candidat;
                }
            }

            if (meilleur == nullptr) {
                throw std::runtime_error(
                    "repartition impossible : pas assez d'enseignants disponibles pour " +
                    codeUe + " en salle " + codeSalle);
            }

            affectesSalle.push_back(*meilleur);
            resultat.emplace_back(*meilleur, codeUe, creneau, codeSalle);
            ++charge[*meilleur];
        }
    }

    return resultat;
}

} // namespace uin::examens
