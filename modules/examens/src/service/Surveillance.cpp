// modules/examens/src/service/Surveillance.cpp
#include "uincampus/examens/service/Surveillance.hpp"

#include <stdexcept>
#include <string_view>
#include <utility>

namespace uin::examens {

namespace {

void verifierChampCsv(std::string_view valeur, std::string_view nom) {
    if (valeur.empty()) {
        throw std::invalid_argument(std::string(nom) + " vide");
    }
    for (char c : valeur) {
        if (c == ';' || c == '\n' || c == '\r') {
            throw std::invalid_argument(std::string(nom) +
                                        " invalide : caractere interdit");
        }
    }
}

} // namespace

Surveillance::Surveillance(std::string matriculeEnseignant, std::string codeUe,
                           Creneau creneau, std::string codeSalle)
    : matriculeEnseignant_(std::move(matriculeEnseignant)),
      codeUe_(std::move(codeUe)),
      creneau_(std::move(creneau)),
      codeSalle_(std::move(codeSalle)) {
    verifierChampCsv(matriculeEnseignant_, "matricule enseignant");
    verifierChampCsv(codeUe_, "code UE");
    verifierChampCsv(codeSalle_, "code salle");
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
