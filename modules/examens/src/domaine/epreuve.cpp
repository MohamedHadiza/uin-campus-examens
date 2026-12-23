#include "uincampus/examens/domaine/epreuve.hpp"

#include <utility>
#include "uincampus/examens/common/exceptions/erreurs.hpp"

namespace uin::examens {

namespace {
void verifierNonVide(const std::string& valeur, const char* champ) {
    if (valeur.empty()) {
        throw ErreurValidation(std::string("Champ obligatoire vide : ") + champ);
    }
}
} // namespace

Epreuve::Epreuve(std::string id,
                 std::string idSession,
                 std::string codeUE,
                 Creneau creneau)
    : id_(std::move(id)),
      idSession_(std::move(idSession)),
      codeUE_(std::move(codeUE)),
      creneau_(std::move(creneau)) {
    verifierNonVide(id_, "id");
    verifierNonVide(idSession_, "idSession");
    verifierNonVide(codeUE_, "codeUE");
}

const std::string& Epreuve::getId() const noexcept {
    return id_;
}

const std::string& Epreuve::getIdSession() const noexcept {
    return idSession_;
}

const std::string& Epreuve::getCodeUE() const noexcept {
    return codeUE_;
}

const Creneau& Epreuve::getCreneau() const noexcept {
    return creneau_;
}

void Epreuve::setCreneau(Creneau creneau) {
    creneau_ = std::move(creneau);
}

} // namespace uin::examens
