#include "uincampus/examens/domaine/session.hpp"
#include "uincampus/examens/common/exceptions/erreurs.hpp"

#include <ostream>

namespace uin::examens {

Session::Session(std::string id, std::string libelle, std::string date_debut, std::string date_fin)
    : id_(std::move(id)),
      libelle_(std::move(libelle)),
      date_debut_(std::move(date_debut)),
      date_fin_(std::move(date_fin)) {
    valider_periode();
}

void Session::valider_periode() const {
    if (id_.empty()) {
        throw ErreurValidation("L'identifiant de session ne peut pas etre vide.");
    }
    if (libelle_.empty()) {
        throw ErreurValidation("Le libelle de session ne peut pas etre vide.");
    }
    if (date_debut_.empty() || date_fin_.empty()) {
        throw ErreurValidation("Les dates de debut et de fin de session sont obligatoires.");
    }
    // Format attendu YYYY-MM-DD pour un ordre lexicographique fiable.
    if (date_debut_ > date_fin_) {
        throw ErreurValidation("La date de debut de session doit etre <= a la date de fin.");
    }
}

const std::string& Session::id() const noexcept { return id_; }
const std::string& Session::libelle() const noexcept { return libelle_; }
const std::string& Session::date_debut() const noexcept { return date_debut_; }
const std::string& Session::date_fin() const noexcept { return date_fin_; }

bool Session::contient_date(const std::string& date) const noexcept {
    return date_debut_ <= date && date <= date_fin_;
}

std::ostream& operator<<(std::ostream& os, const Session& s) {
    return os << "[" << s.type_session() << "] " << s.id() << " - " << s.libelle()
              << " (" << s.date_debut() << " -> " << s.date_fin() << ")";
}

} // namespace uin::examens
