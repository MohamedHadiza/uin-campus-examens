#pragma once

#include <memory>
#include <string>
#include <vector>

#include "uincampus/examens/domaine/epreuve.hpp"
#include "uincampus/examens/domaine/salle.hpp"
#include "uincampus/examens/domaine/session.hpp"

namespace uin::examens {

struct Inscription {
    std::string code_ue;
    std::string matricule;
};

std::vector<std::unique_ptr<Session>> importerSessions(const std::string& chemin);
std::vector<Epreuve> importerEpreuves(const std::string& chemin);
std::vector<Salle> importerSalles(const std::string& chemin);
std::vector<std::string> importerEnseignants(const std::string& chemin);
std::vector<Inscription> importerInscriptions(const std::string& chemin);

}  // namespace uin::examens