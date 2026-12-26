#include "uincampus/examens/service/RepartiteurSurveillances.hpp"

#include <stdexcept>
#include <utility>

namespace uin::examens {

bool RepartiteurSurveillances::peutAffecter(const std::string& matriculeEnseignant,
                                            const Creneau& creneau) const
{
    for (const Surveillance& surveillance : surveillances_) {
        if (surveillance.matriculeEnseignant() == matriculeEnseignant &&
            surveillance.creneau().chevauche(creneau)) {
            return false;
        }
    }
    return true;
}

const Surveillance& RepartiteurSurveillances::affecter(std::string matriculeEnseignant,
                                                       const Epreuve& epreuve, const Salle& salle)
{
    if (!peutAffecter(matriculeEnseignant, epreuve.getCreneau())) {
        throw std::invalid_argument("enseignant deja en surveillance sur ce creneau");
    }

    surveillances_.emplace_back(std::move(matriculeEnseignant), epreuve.getCodeUE(),
                                epreuve.getCreneau(), salle.code());
    return surveillances_.back();
}

const std::vector<Surveillance>& RepartiteurSurveillances::surveillances() const noexcept
{
    return surveillances_;
}

} // namespace uin::examens