#include "uincampus/examens/service/Surveillance.hpp"

#include <stdexcept>
#include <utility>

namespace uin::examens {

Surveillance::Surveillance(std::string matriculeEnseignant,
                           std::string codeUe,
                           Creneau creneau,
                           std::string codeSalle)
    : matriculeEnseignant_(std::move(matriculeEnseignant)),
      codeUe_(std::move(codeUe)),
      creneau_(std::move(creneau)),
      codeSalle_(std::move(codeSalle)) {
    // Vérification de l'invariant : aucun objet invalide.
    // TODO(C) : remplacer par ErreurExamens quand C le fournit.
    if (matriculeEnseignant_.empty()) {
        throw std::invalid_argument("matricule enseignant vide");
    }
    if (codeUe_.empty()) {
        throw std::invalid_argument("code UE vide");
    }
    if (codeSalle_.empty()) {
        throw std::invalid_argument("code salle vide");
    }
}

const std::string& Surveillance::matriculeEnseignant() const noexcept {
    return matriculeEnseignant_;
}

const std::string& Surveillance::codeUe() const noexcept {
    return codeUe_;
}

const Creneau& Surveillance::creneau() const noexcept {
    return creneau_;
}

const std::string& Surveillance::codeSalle() const noexcept {
    return codeSalle_;
}

} // namespace uin::examens