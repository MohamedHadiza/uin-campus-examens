#pragma once

#include "uincampus/examens/domaine/session.hpp"

namespace uin::examens {

// Role : session d'examens de rattrapage avec delai de convocation propre.
// Invariant : herite des invariants de Session (delai_convocation_jours >= 0).
class SessionRattrapage final : public Session {
public:
    SessionRattrapage(std::string id,
                      std::string libelle,
                      std::string date_debut,
                      std::string date_fin,
                      int delai_convocation_jours = 7);

    [[nodiscard]] const char* type_session() const noexcept override;
    [[nodiscard]] int delai_convocation_jours() const noexcept override;

private:
    int delai_jours_{7};
};

} // namespace uin::examens
