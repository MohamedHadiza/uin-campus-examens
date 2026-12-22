#pragma once

#include <iosfwd>
#include <string>

namespace uin::examens {

// Role : objet valeur representant un creneau d'epreuve (date, heure de debut, duree).
// Invariant : date et heure valides (HH:MM), duree_minutes > 0, fin = debut + duree_minutes.
class Creneau {
public:
    Creneau(std::string date, std::string heure_debut, int duree_minutes);

    [[nodiscard]] const std::string& date() const noexcept;
    [[nodiscard]] const std::string& heure_debut() const noexcept;
    [[nodiscard]] int duree_minutes() const noexcept;
    [[nodiscard]] int debut_minutes() const;
    [[nodiscard]] int fin_minutes() const;

    [[nodiscard]] bool chevauche(const Creneau& autre) const;
    [[nodiscard]] bool operator==(const Creneau& autre) const noexcept = default;

private:
    std::string date_;
    std::string heure_debut_;
    int duree_minutes_{0};
};

std::ostream& operator<<(std::ostream& os, const Creneau& c);

} // namespace uin::examens
