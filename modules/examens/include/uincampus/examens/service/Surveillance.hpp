#pragma once

#include <string>

#include "uincampus/examens/domaine/creneau.hpp"

namespace uin::examens {

// Classe : Surveillance
// Rôle : l'affectation d'un enseignant à la surveillance d'une épreuve.
// Invariant : matricule enseignant et code UE non vides,
// code salle non vide. Le créneau est toujours valide.
class Surveillance {
  public:
    Surveillance(std::string matriculeEnseignant, std::string codeUe, Creneau creneau,
                 std::string codeSalle);

    [[nodiscard]] const std::string& matriculeEnseignant() const noexcept;
    [[nodiscard]] const std::string& codeUe() const noexcept;
    [[nodiscard]] const Creneau& creneau() const noexcept;
    [[nodiscard]] const std::string& codeSalle() const noexcept;

  private:
    std::string matriculeEnseignant_;
    std::string codeUe_;
    Creneau creneau_;
    std::string codeSalle_;
};

} // namespace uin::examens