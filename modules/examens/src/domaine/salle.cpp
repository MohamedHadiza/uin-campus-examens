#include "uincampus/examens/domaine/salle.hpp"
#include "uincampus/examens/common/exceptions/erreurs.hpp"

#include <ostream>

namespace uin::examens {

Salle::Salle(std::string code, int capacite)
    : code_(std::move(code)), capacite_(capacite) {
    if (code_.empty()) {
        throw ErreurValidation("Le code de la salle ne peut pas etre vide.");
    }
    if (capacite_ <= 0) {
        throw ErreurValidation("La capacite de la salle doit etre strictement positive.");
    }
}

const std::string& Salle::code() const noexcept {
    return code_;
}

int Salle::capacite() const noexcept {
    return capacite_;
}

bool Salle::peut_accueillir(int effectif) const noexcept {
    return effectif >= 0 && capacite_ >= effectif;
}

std::ostream& operator<<(std::ostream& os, const Salle& s) {
    return os << s.code() << " (capacite: " << s.capacite() << ")";
}

} // namespace uin::examens
