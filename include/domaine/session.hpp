#pragma once

#include <iosfwd>
#include <string>

namespace uin::examens {

// Role : classe de base abstraite representant une session d'examens.
// Invariant : id, libelle, date_debut et date_fin non vides, date_debut <= date_fin.
class Session {
public:
    Session(std::string id, std::string libelle, std::string date_debut, std::string date_fin);
    virtual ~Session() = default;

    Session(const Session&) = default;
    Session& operator=(const Session&) = default;
    Session(Session&&) = default;
    Session& operator=(Session&&) = default;

    [[nodiscard]] const std::string& id() const noexcept;
    [[nodiscard]] const std::string& libelle() const noexcept;
    [[nodiscard]] const std::string& date_debut() const noexcept;
    [[nodiscard]] const std::string& date_fin() const noexcept;

    [[nodiscard]] bool contient_date(const std::string& date) const noexcept;

    [[nodiscard]] virtual const char* type_session() const noexcept = 0;
    [[nodiscard]] virtual int delai_convocation_jours() const noexcept = 0;

protected:
    void valider_periode() const;

private:
    std::string id_;
    std::string libelle_;
    std::string date_debut_;
    std::string date_fin_;
};

std::ostream& operator<<(std::ostream& os, const Session& s);

} // namespace uin::examens
