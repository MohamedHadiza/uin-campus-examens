// modules/examens/include/uincampus/examens/service/Convocation.hpp
#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "uincampus/examens/domaine/creneau.hpp"

namespace uin::examens {

// Classe : Convocation
// Rôle : représente la convocation d'un étudiant inscrit à une épreuve (EXA-04).
// Invariant : matriculeEtudiant, nomEtudiant, codeUe, codeSalle non vides et sans ';', '\n', '\r' ; place > 0.
class Convocation {
  public:
    Convocation(std::string matriculeEtudiant, std::string nomEtudiant,
                std::string codeUe, Creneau creneau, std::string codeSalle,
                int place);

    [[nodiscard]] const std::string& matriculeEtudiant() const noexcept;
    [[nodiscard]] const std::string& nomEtudiant() const noexcept;
    [[nodiscard]] const std::string& codeUe() const noexcept;
    [[nodiscard]] const Creneau& creneau() const noexcept;
    [[nodiscard]] const std::string& codeSalle() const noexcept;
    [[nodiscard]] int place() const noexcept;

    [[nodiscard]] bool operator==(const Convocation& autre) const = default;

    static void exporterCsv(std::ostream& sortie,
                            const std::vector<Convocation>& convocations);

  private:
    std::string matriculeEtudiant_;
    std::string nomEtudiant_;
    std::string codeUe_;
    Creneau creneau_;
    std::string codeSalle_;
    int place_ = 0;
};

} // namespace uin::examens
