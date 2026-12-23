#pragma once

#include <string>

#include "uincampus/examens/domaine/Creneau.hpp"

namespace uin::examens {

// Classe : Convocation
// Rôle : le papier donné à l'étudiant pour une épreuve.
// Invariant : matricule et code UE non vides, code salle non vide,
// place > 0. Le créneau est toujours valide.
class Convocation {
  public:
    Convocation(std::string matriculeEtudiant, std::string codeUe, Creneau creneau,
                std::string codeSalle, int place);

    [[nodiscard]] const std::string& matriculeEtudiant() const noexcept;
    [[nodiscard]] const std::string& codeUe() const noexcept;
    [[nodiscard]] const Creneau& creneau() const noexcept;
    [[nodiscard]] const std::string& codeSalle() const noexcept;
    [[nodiscard]] int place() const noexcept;

  private:
    std::string matriculeEtudiant_;
    std::string codeUe_;
    creneau creneau_;
    std::string codeSalle_;
    int place_;
};

} // namespace uin::examens