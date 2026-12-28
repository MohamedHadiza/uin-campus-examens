#include "uincampus/examens/domaine/affectation_salle.hpp"

#include <utility>

#include "uincampus/examens/common/exceptions/erreurs.hpp"

namespace uin::examens {

AffectationSalle::AffectationSalle(std::string idEpreuve,
                                   std::string codeSalle,
                                   std::size_t capaciteSalle)
    : idEpreuve_(std::move(idEpreuve)),
      codeSalle_(std::move(codeSalle)),
      capaciteSalle_(capaciteSalle) {
    if (idEpreuve_.empty()) {
        throw ErreurValidation("Champ obligatoire vide : idEpreuve");
    }
    if (codeSalle_.empty()) {
        throw ErreurValidation("Champ obligatoire vide : codeSalle");
    }
    if (capaciteSalle_ == 0) {
        throw ErreurValidation("Capacite de salle invalide : doit etre > 0");
    }
}

void AffectationSalle::ajouterPlace(const Place& place) {
    if (places_.size() >= capaciteSalle_) {
        throw ErreurValidation("Capacite de salle depassee pour l'affectation");
    }
    places_.push_back(place);
}

const std::string& AffectationSalle::idEpreuve() const noexcept {
    return idEpreuve_;
}

const std::string& AffectationSalle::codeSalle() const noexcept {
    return codeSalle_;
}

std::size_t AffectationSalle::capaciteSalle() const noexcept {
    return capaciteSalle_;
}

const std::vector<Place>& AffectationSalle::places() const noexcept {
    return places_;
}

} // namespace uin::examens
