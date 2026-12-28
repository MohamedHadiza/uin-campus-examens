#include "uincampus/examens/domaine/session_rattrapage.hpp"
#include "uincampus/examens/common/exceptions/erreurs.hpp"

namespace uin::examens {

SessionRattrapage::SessionRattrapage(std::string id,
                                     std::string libelle,
                                     std::string date_debut,
                                     std::string date_fin,
                                     int delai_convocation_jours)
    : Session(std::move(id), std::move(libelle), std::move(date_debut), std::move(date_fin)),
      delai_jours_(delai_convocation_jours) {
    if (delai_jours_ < 0) {
        throw ErreurValidation("Le delai de convocation ne peut pas etre negatif.");
    }
}

const char* SessionRattrapage::type_session() const noexcept {
    return "RATTRAPAGE";
}

int SessionRattrapage::delai_convocation_jours() const noexcept {
    return delai_jours_;
}

} // namespace uin::examens
