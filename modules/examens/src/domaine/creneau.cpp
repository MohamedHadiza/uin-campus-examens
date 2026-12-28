#include "uincampus/examens/domaine/creneau.hpp"
#include "uincampus/examens/common/exceptions/erreurs.hpp"

#include <ostream>
#include <string_view>

namespace uin::examens {

namespace {

int parse_heure_minutes(std::string_view hhmm) {
    if (hhmm.size() != 5 || hhmm[2] != ':') {
        throw ErreurValidation("Format d'heure invalide (attendu HH:MM) : " + std::string(hhmm));
    }
    if (hhmm[0] < '0' || hhmm[0] > '9' || hhmm[1] < '0' || hhmm[1] > '9' ||
        hhmm[3] < '0' || hhmm[3] > '9' || hhmm[4] < '0' || hhmm[4] > '9') {
        throw ErreurValidation("Heure non numerique : " + std::string(hhmm));
    }
    const int h = (hhmm[0] - '0') * 10 + (hhmm[1] - '0');
    const int m = (hhmm[3] - '0') * 10 + (hhmm[4] - '0');
    if (h < 0 || h > 23 || m < 0 || m > 59) {
        throw ErreurValidation("Heure hors limites : " + std::string(hhmm));
    }
    return h * 60 + m;
}

} // namespace

Creneau::Creneau(std::string date, std::string heure_debut, int duree_minutes)
    : date_(std::move(date)), heure_debut_(std::move(heure_debut)), duree_minutes_(duree_minutes) {
    if (date_.empty()) {
        throw ErreurValidation("La date du creneau ne peut pas etre vide.");
    }
    (void)parse_heure_minutes(heure_debut_);
    if (duree_minutes_ <= 0) {
        throw ErreurValidation("La duree du creneau doit etre strictement positive.");
    }
}

const std::string& Creneau::date() const noexcept {
    return date_;
}

const std::string& Creneau::heure_debut() const noexcept {
    return heure_debut_;
}

int Creneau::duree_minutes() const noexcept {
    return duree_minutes_;
}

int Creneau::debut_minutes() const {
    return parse_heure_minutes(heure_debut_);
}

int Creneau::fin_minutes() const {
    return debut_minutes() + duree_minutes_;
}

bool Creneau::chevauche(const Creneau& autre) const {
    if (date_ != autre.date_) {
        return false;
    }
    const int debut_a = debut_minutes();
    const int fin_a = debut_a + duree_minutes_;
    const int debut_b = autre.debut_minutes();
    const int fin_b = debut_b + autre.duree_minutes_;
    return (debut_a < fin_b) && (debut_b < fin_a);
}

std::ostream& operator<<(std::ostream& os, const Creneau& c) {
    return os << c.date() << " " << c.heure_debut() << " (" << c.duree_minutes() << " min)";
}

} // namespace uin::examens
