#include "uincampus/examens/domaine/Convocation.hpp"

#include <stdexcept>
#include <utility>

namespace uin::examens {

Convocation::Convocation(std::string matriculeEtudiant,
                         std::string codeUe,
                         creneau creneau,
                         std::string codeSalle,
                         int place)
    : matriculeEtudiant_(std::move(matriculeEtudiant)),
      codeUe_(std::move(codeUe)),
      creneau_(std::move(creneau)),
      codeSalle_(std::move(codeSalle))  ,
      place_(place) {
    // Vérification de l'invariant : aucun objet invalide.
    // TODO(C) : remplacer par ErreurExamens quand C le fournit.
    if (matriculeEtudiant_.empty()) {
        throw std::invalid_argument("matricule etudiant vide");
    }
    if (codeUe_.empty()) {
        throw std::invalid_argument("code UE vide");
    }
    if (codeSalle_.empty()) {
        throw std::invalid_argument("code salle vide");
    }
    if (place_ <= 0) {
        throw std::invalid_argument("place doit etre > 0");
    }
}

const std::string& Convocation::matriculeEtudiant() const noexcept {
    return matriculeEtudiant_;
}

const std::string& Convocation::codeUe() const noexcept {
    return codeUe_;
}

const creneau& Convocation::creneau() const noexcept {
    return creneau_;
}

const std::string& Convocation::codeSalle() const noexcept {
    return codeSalle_;
}

int Convocation::place() const noexcept {
    return place_;
}

} // namespace uin::examens