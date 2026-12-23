#pragma once

#include <iosfwd>
#include <string>

namespace uin::examens {

// Role : entite representant une salle d'examen identifiable par son code.
// Invariant : code non vide, capacite > 0.
class Salle {
public:
    Salle(std::string code, int capacite);

    [[nodiscard]] const std::string& code() const noexcept;
    [[nodiscard]] int capacite() const noexcept;
    [[nodiscard]] bool peut_accueillir(int effectif) const noexcept;

    [[nodiscard]] bool operator==(const Salle& autre) const noexcept = default;

private:
    std::string code_;
    int capacite_{0};
};

std::ostream& operator<<(std::ostream& os, const Salle& s);

} // namespace uin::examens
