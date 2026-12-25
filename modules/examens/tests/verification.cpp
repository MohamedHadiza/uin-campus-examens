#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>

#include "uincampus/examens/common/lecteur_csv.hpp"
#include "uincampus/examens/common/version.hpp"
#include "uincampus/examens/domaine/creneau.hpp"
#include "uincampus/examens/common/exceptions/erreurs.hpp"

using uin::examens::Creneau;
using uin::examens::LecteurCsv;
using uin::examens::ErreurFichier;
using uin::examens::ErreurValidation;

namespace {

/// Exécute des cas de vérification et affiche OK ou ECHEC pour chacun.
/// Invariant : le nombre d'échecs ne dépasse jamais le nombre de cas.
class Verificateur {
public:
    /// Cas normal : réussit si le test retourne true.
    void cas(const std::string& nom, const std::function<bool()>& test) {
        ++total_;
        bool ok = false;
        try {
            ok = test();
        } catch (const std::exception& e) {
            std::cout << "  exception inattendue : " << e.what() << '\n';
        }
        afficher(nom, ok);
    }

    /// Cas d'erreur : réussit si l'action lance l'exception attendue.
    template <typename Exception>
    void casErreur(const std::string& nom, const std::function<void()>& action) {
        ++total_;
        bool ok = false;
        try {
            action();  // rien lancé : le cas échoue
        } catch (const Exception&) {
            ok = true;  // exception attendue : le cas réussit
        } catch (const std::exception& e) {
            std::cout << "  autre exception : " << e.what() << '\n';
        }
        afficher(nom, ok);
    }

    /// Affiche le bilan et retourne le code de sortie (0 si tout passe).
    [[nodiscard]] int bilan() const {
        std::cout << '\n'
                  << (total_ - echecs_) << " cas réussis sur " << total_ << '\n';
        return echecs_ == 0 ? 0 : 1;
    }

private:
    void afficher(const std::string& nom, bool ok) {
        std::cout << (ok ? "OK     " : "ECHEC  ") << nom << '\n';
        if (!ok) {
            ++echecs_;
        }
    }

    int total_ = 0;
    int echecs_ = 0;
};

}  // namespace

int main() {
    Verificateur v;

    // --- Version ---------------------------------------------------------
    v.cas("la version n'est pas vide",
          [] { return !uin::examens::version().empty(); });

    // --- Creneau : cas nominaux et limites -------------------------------
    v.cas("la fin d'un creneau est son debut plus sa duree", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        return c.debut_minutes() == 480 && c.fin_minutes() == 600;
    });

    v.cas("deux creneaux adjacents ne se chevauchent pas", [] {
        const Creneau a("2026-12-28", "08:00", 120);  // de 8h a 10h
        const Creneau b("2026-12-28", "10:00", 60);   // de 10h a 11h
        return !a.chevauche(b);
    });

    v.cas("deux creneaux qui se recouvrent partiellement se chevauchent", [] {
        const Creneau a("2026-12-28", "08:00", 120);
        const Creneau b("2026-12-28", "09:00", 60);
        return a.chevauche(b);
    });

    v.cas("deux creneaux a la meme heure mais a des dates differentes ne se chevauchent pas",
          [] {
              const Creneau a("2026-12-28", "08:00", 120);
              const Creneau b("2026-12-29", "08:00", 120);
              return !a.chevauche(b);
          });

    // --- Creneau : cas d'erreur ------------------------------------------
    v.casErreur<ErreurValidation>("une duree de 0 est refusee", [] {
        Creneau("2026-12-28", "08:00", 0);
    });

    v.casErreur<ErreurValidation>("une heure invalide est refusee", [] {
        Creneau("2026-12-28", "25:99", 60);
    });

    // --- Lecture CSV -----------------------------------------------------
    v.cas("decouper separe une ligne en trois champs", [] {
        const auto champs = LecteurCsv::decouper("a;b;c");
        return champs.size() == 3 && champs[0] == "a" && champs[2] == "c";
    });

    v.casErreur<ErreurFichier>("un fichier absent est refuse", [] {
        static_cast<void>(LecteurCsv::lireLignes("/tmp/fichier_qui_n_existe_pas.csv"));
    });

    // --- Aller-retour par fichier ----------------------------------------
    v.cas("un fichier ecrit puis relu donne les memes lignes", [] {
        const auto chemin = std::filesystem::temp_directory_path() / "uin_verification.csv";
        {
            std::ofstream sortie(chemin);
            sortie << "S1;80\n" << "S2;120\n";
        }
        const auto lignes = LecteurCsv::lireLignes(chemin.string());
        std::filesystem::remove(chemin);
        return lignes.size() == 2 && lignes[0] == "S1;80" && lignes[1] == "S2;120";
    });

    return v.bilan();
}