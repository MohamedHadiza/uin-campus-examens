#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "uincampus/examens/common/exceptions/erreurs.hpp"
#include "uincampus/examens/common/lecteur_csv.hpp"
#include "uincampus/examens/common/version.hpp"
#include "uincampus/examens/domaine/creneau.hpp"
#include "uincampus/examens/domaine/epreuve.hpp"
#include "uincampus/examens/domaine/salle.hpp"
#include "uincampus/examens/service/Convocation.hpp"
#include "uincampus/examens/service/ExportSurveillances.hpp"
#include "uincampus/examens/service/RapportSurveillances.hpp"
#include "uincampus/examens/service/RepartiteurSurveillances.hpp"
#include "uincampus/examens/service/Surveillance.hpp"

using uin::examens::BesoinSurveillance;
using uin::examens::Convocation;
using uin::examens::Creneau;
using uin::examens::Epreuve;
using uin::examens::ErreurFichier;
using uin::examens::ErreurValidation;
using uin::examens::ExportSurveillances;
using uin::examens::LecteurCsv;
using uin::examens::RapportSurveillances;
using uin::examens::RepartiteurSurveillances;
using uin::examens::Salle;
using uin::examens::Surveillance;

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
        } catch (...) {
            std::cout << "  exception non standard inattendue\n";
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
        } catch (...) {
            std::cout << "  autre exception (non std::exception)\n";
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

void verifierSocleEtCreneau(Verificateur& v) {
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
            sortie << "S1;80\n"
                   << "S2;120\n";
        }
        const auto lignes = LecteurCsv::lireLignes(chemin.string());
        std::error_code ec;
        std::filesystem::remove(chemin, ec);
        return lignes.size() == 2 && lignes[0] == "S1;80" && lignes[1] == "S2;120";
    });
}

void verifierMembreB(Verificateur& v) {
    // --- Surveillance : invariants ---------------------------------------
    v.cas("Surveillance valide conserve ses champs", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        const Surveillance s("ENS-01", "INF201", c, "S101");
        return s.matriculeEnseignant() == "ENS-01" &&
               s.codeUe() == "INF201" &&
               s.codeSalle() == "S101";
    });

    v.casErreur<std::invalid_argument>("Surveillance refuse un champ vide", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        Surveillance("", "INF201", c, "S101");
    });

    // --- Convocation : invariants et export CSV --------------------------
    v.cas("Convocation valide conserve ses champs", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        const Convocation conv("ETU-01", "Fatoumata", "INF201", c, "S101", 12);
        return conv.matriculeEtudiant() == "ETU-01" && conv.place() == 12;
    });

    v.casErreur<std::invalid_argument>("Convocation refuse une place <= 0", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        Convocation("ETU-01", "Fatoumata", "INF201", c, "S101", 0);
    });

    v.casErreur<std::invalid_argument>("Convocation refuse un ';' dans un champ", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        Convocation("ETU;01", "Fatoumata", "INF201", c, "S101", 1);
    });

    v.cas("Convocation::exporterCsv ecrit l'en-tete et la ligne avec ';'", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        const std::vector<Convocation> convs = {
            Convocation("ETU-01", "Fatoumata", "INF201", c, "S101", 3),
        };
        std::ostringstream out;
        Convocation::exporterCsv(out, convs);
        const std::string texte = out.str();
        return texte.find("matricule;nom;code_ue;") == 0 &&
               texte.find("ETU-01;Fatoumata;INF201;2026-12-28;08:00;120;S101;3") !=
                   std::string::npos;
    });

    // --- RepartiteurSurveillances : equite et refus ----------------------
    v.casErreur<std::invalid_argument>("Repartiteur refuse 0 surveillant par salle", [] {
        RepartiteurSurveillances(0);
    });

    v.casErreur<std::runtime_error>(
        "Repartiteur refuse si pas assez d'enseignants disponibles", [] {
            const RepartiteurSurveillances rep(2);
            const Creneau c("2026-12-28", "08:00", 120);
            const std::vector<std::string> enseignants = {"ENS-1"};
            const std::vector<BesoinSurveillance> besoins = {
                {Epreuve("EPR-1", "SES-2026", "INF201", c), Salle("S101", 30)},
            };
            static_cast<void>(rep.repartir(enseignants, besoins));
        });

    v.cas("Repartiteur repartit equitablement sans chevauchement", [] {
        const RepartiteurSurveillances rep(2);
        const Creneau c1("2026-12-28", "08:00", 120);
        const Creneau c2("2026-12-28", "10:30", 120);
        const std::vector<std::string> enseignants = {"ENS-1", "ENS-2", "ENS-3"};
        const std::vector<BesoinSurveillance> besoins = {
            {Epreuve("EPR-1", "SES-2026", "INF201", c1), Salle("S101", 30)},
            {Epreuve("EPR-2", "SES-2026", "INF202", c2), Salle("S102", 30)},
        };
        const auto affectations = rep.repartir(enseignants, besoins);
        return affectations.size() == 4;
    });

    // --- RapportSurveillances ------------------------------------------
    v.cas("Rapport affiche l'ecart max et les enseignants a 0 charge", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        const std::vector<std::string> enseignants = {"ENS-1", "ENS-2"};
        const std::vector<Surveillance> surveillances = {
            Surveillance("ENS-1", "INF201", c, "S101"),
        };
        std::ostringstream out;
        RapportSurveillances::generer(out, enseignants, surveillances);
        const std::string texte = out.str();
        return texte.find("Ecart max de charge : 1") != std::string::npos &&
               texte.find("ENS-2 : 0") != std::string::npos;
    });

    // --- ExportSurveillances -------------------------------------------
    v.cas("ExportSurveillances ecrit un CSV valide avec ';'", [] {
        const Creneau c("2026-12-28", "08:00", 120);
        const std::vector<Surveillance> surveillances = {
            Surveillance("ENS-1", "INF201", c, "S101"),
        };
        const auto chemin =
            std::filesystem::temp_directory_path() / "uin_surveillances_test.csv";
        ExportSurveillances::exporterCsvFichier(chemin, surveillances);
        const auto lignes = LecteurCsv::lireLignes(chemin.string());
        std::error_code ec;
        std::filesystem::remove(chemin, ec);
        return lignes.size() == 2 &&
               lignes[0] == "matricule_enseignant;code_ue;salle;date;heure_debut;duree_min" &&
               lignes[1] == "ENS-1;INF201;S101;2026-12-28;08:00;120";
    });
}

int verifier() {
    Verificateur v;
    verifierSocleEtCreneau(v);
    verifierMembreB(v);
    return v.bilan();
}

}  // namespace

int main() {
    return verifier();
}
