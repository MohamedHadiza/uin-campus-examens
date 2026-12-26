#pragma once

#include <string>
#include <vector>

#include "uincampus/examens/domaine/creneau.hpp"
#include "uincampus/examens/domaine/epreuve.hpp"
#include "uincampus/examens/domaine/salle.hpp"
#include "uincampus/examens/service/Surveillance.hpp"

namespace uin::examens {

// Classe : RepartiteurSurveillances
// Rôle : affecter les enseignants aux épreuves, sans chevauchement.
// Invariant : un enseignant ne surveille jamais deux épreuves
// dont les créneaux se chevauchent.
class RepartiteurSurveillances {
  public:
    RepartiteurSurveillances() = default;

    [[nodiscard]] bool peutAffecter(const std::string& matriculeEnseignant,
                                    const Creneau& creneau) const;

    // TODO(C) : remplacer par ErreurExamens quand C le fournit.
    const Surveillance& affecter(std::string matriculeEnseignant,
                                 const Epreuve& epreuve,
                                 const Salle& salle);

    [[nodiscard]] const std::vector<Surveillance>& surveillances() const noexcept;

  private:
    std::vector<Surveillance> surveillances_;
};

} // namespace uin::examens