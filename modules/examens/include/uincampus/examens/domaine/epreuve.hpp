#pragma once

#include <string>
#include "uincampus/examens/domaine/creneau.hpp"

namespace uin::examens {

class Epreuve {
public:
    Epreuve(std::string id,
            std::string idSession,
            std::string codeUE,
            Creneau creneau);

    const std::string& getId() const noexcept;
    const std::string& getIdSession() const noexcept;
    const std::string& getCodeUE() const noexcept;
    const Creneau& getCreneau() const noexcept;

    void setCreneau(Creneau creneau);

private:
    std::string id_;
    std::string idSession_;
    std::string codeUE_;
    Creneau creneau_;
};

} // namespace uin::examens
