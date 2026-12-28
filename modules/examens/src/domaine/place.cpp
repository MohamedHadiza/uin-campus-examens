#include "uincampus/examens/domaine/place.hpp"

#include <utility>

#include "uincampus/examens/common/exceptions/erreurs.hpp"

namespace uin::examens {

Place::Place(std::string matricule, int numero)
    : matricule_(std::move(matricule)),
      numero_(numero) {
    if (matricule_.empty()) {
        throw ErreurValidation("Champ obligatoire vide : matricule");
    }
    if (numero_ <= 0) {
        throw ErreurValidation("Numero de place invalide : doit etre > 0");
    }
}

const std::string& Place::matricule() const noexcept {
    return matricule_;
}

int Place::numero() const noexcept {
    return numero_;
}

} // namespace uin::examens
