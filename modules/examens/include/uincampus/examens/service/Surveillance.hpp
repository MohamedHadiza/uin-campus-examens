// modules/examens/include/uincampus/examens/service/Surveillance.hpp
#pragma once

#include <string>
#include <string_view>

#include "uincampus/examens/domaine/creneau.hpp"

namespace uin::examens {

// Classe : Surveillance
// Rôle : associe un enseignant (par matricule) à une épreuve, une salle et un créneau.
// Invariant : matriculeEnseignant, codeUe et codeSalle sont non vides et sans ';', '\n', '\r'.
class Surveillance {
  public:
    Surveillance(std::string matriculeEnseignant, std::string codeUe, Creneau creneau,
                 std::string codeSalle);

    [[nodiscard]] const std::string& matriculeEnseignant() const noexcept;
    [[nodiscard]] const std::string& codeUe() const noexcept;
    [[nodiscard]] const Creneau& creneau() const noexcept;
    [[nodiscard]] const std::string& codeSalle() const noexcept;

    [[nodiscard]] bool operator==(const Surveillance& autre) const = default;

  private:
    std::string matriculeEnseignant_;
    std::string codeUe_;
    Creneau creneau_;
    std::string codeSalle_;
};

} // namespace uin::examens
