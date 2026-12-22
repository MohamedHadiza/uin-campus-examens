#pragma once

#include "uincampus/examens/domaine/session.hpp"

namespace uin::examens {

// Role : session d'examens normale avec delai de convocation standard.
// Invariant : herite des invariants de Session (delai_convocation_jours >= 0).
class SessionNormale final : public Session {
public:
    SessionNormale(std::string id,
                   std::string libelle,
                   std::string date_debut,
                   std::string date_fin,
                   int delai_convocation_jours = 15);

    [[nodiscard]] const char* type_session() const noexcept override;
    [[nodiscard]] int delai_convocation_jours() const noexcept override;

private:
    int delai_jours_{15};
};

} // namespace uin::examens
