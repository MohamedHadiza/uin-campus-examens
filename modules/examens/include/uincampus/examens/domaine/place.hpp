#pragma once

#include <string>

namespace uin::examens {

// Role : represente une place attribuee a un etudiant dans une salle d'examen.
// Invariant : matricule non vide et numero strictement positif (> 0).
class Place {
public:
    Place(std::string matricule, int numero);

    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] int numero() const noexcept;

private:
    std::string matricule_;
    int numero_;
};

} // namespace uin::examens
