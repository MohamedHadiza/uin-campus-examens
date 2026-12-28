// modules/examens/src/service/Convocation.cpp
#include "uincampus/examens/service/Convocation.hpp"

#include <ostream>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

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

Convocation::Convocation(std::string matriculeEtudiant, std::string nomEtudiant,
                         std::string codeUe, Creneau creneau,
                         std::string codeSalle, int place)
    : matriculeEtudiant_(std::move(matriculeEtudiant)),
      nomEtudiant_(std::move(nomEtudiant)),
      codeUe_(std::move(codeUe)),
      creneau_(std::move(creneau)),
      codeSalle_(std::move(codeSalle)),
      place_(place) {
    verifierChampCsv(matriculeEtudiant_, "matricule etudiant");
    verifierChampCsv(nomEtudiant_, "nom etudiant");
    verifierChampCsv(codeUe_, "code UE");
    verifierChampCsv(codeSalle_, "code salle");
    if (place_ <= 0) {
        throw std::invalid_argument("numero de place invalide");
    }
}

const std::string& Convocation::matriculeEtudiant() const noexcept {
    return matriculeEtudiant_;
}

const std::string& Convocation::nomEtudiant() const noexcept {
    return nomEtudiant_;
}

const std::string& Convocation::codeUe() const noexcept {
    return codeUe_;
}

const Creneau& Convocation::creneau() const noexcept {
    return creneau_;
}

const std::string& Convocation::codeSalle() const noexcept {
    return codeSalle_;
}

int Convocation::place() const noexcept {
    return place_;
}

void Convocation::exporterCsv(std::ostream& sortie,
                              const std::vector<Convocation>& convocations) {
    sortie << "matricule;nom;code_ue;date;heure_debut;duree_min;salle;place\n";
    for (const Convocation& c : convocations) {
        sortie << c.matriculeEtudiant() << ';'
               << c.nomEtudiant() << ';'
               << c.codeUe() << ';'
               << c.creneau().date() << ';'
               << c.creneau().heure_debut() << ';'
               << c.creneau().duree_minutes() << ';'
               << c.codeSalle() << ';'
               << c.place() << '\n';
    }
    sortie.flush();
    if (!sortie.good()) {
        throw std::runtime_error(
            "Erreur lors de l'ecriture du CSV des convocations");
    }
}

} // namespace uin::examens
