// modules/examens/include/uincampus/examens/service/RepartiteurSurveillances.hpp
#pragma once

#include <string>
#include <vector>

#include "uincampus/examens/domaine/epreuve.hpp"
#include "uincampus/examens/domaine/salle.hpp"
#include "uincampus/examens/service/Surveillance.hpp"

namespace uin::examens {

// Structure : BesoinSurveillance
// Rôle : décrit une paire (épreuve, salle) nécessitant des surveillants.
// Invariant : l'épreuve et la salle correspondent à des entités valides.
struct BesoinSurveillance {
    Epreuve epreuve;
    Salle salle;
};

// Classe : RepartiteurSurveillances
// Rôle : répartit équitablement les surveillances sans chevauchement (EXA-03).
// Invariant : surveillantsParSalle_ > 0 (défaut 2) ; échec = aucune mutation d'état.
class RepartiteurSurveillances {
  public:
    explicit RepartiteurSurveillances(int surveillantsParSalle = 2);

    [[nodiscard]] int surveillantsParSalle() const noexcept;

    // TODO(C) : remplacer std::runtime_error par ErreurExamens si standardisé.
    [[nodiscard]] std::vector<Surveillance> repartir(
        const std::vector<std::string>& matriculesEnseignants,
        const std::vector<BesoinSurveillance>& besoins) const;

  private:
    int surveillantsParSalle_ = 2;
};

} // namespace uin::examens
