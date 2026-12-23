#pragma once

#include <string>
#include <vector>

#include "uincampus/examens/domaine/place.hpp"

namespace uin::examens {

// Role : represente l'affectation d'une salle a une epreuve avec la liste ordonnee des places attribuées.
// Invariant : idEpreuve et codeSalle non vides, capaciteSalle > 0, places.size() <= capaciteSalle.
class AffectationSalle {
public:
    AffectationSalle(std::string idEpreuve, std::string codeSalle, std::size_t capaciteSalle);

    void ajouterPlace(const Place& place);

    [[nodiscard]] const std::string& idEpreuve() const noexcept;
    [[nodiscard]] const std::string& codeSalle() const noexcept;
    [[nodiscard]] std::size_t capaciteSalle() const noexcept;
    [[nodiscard]] const std::vector<Place>& places() const noexcept;

private:
    std::string idEpreuve_;
    std::string codeSalle_;
    std::size_t capaciteSalle_;
    std::vector<Place> places_;
};

} // namespace uin::examens
