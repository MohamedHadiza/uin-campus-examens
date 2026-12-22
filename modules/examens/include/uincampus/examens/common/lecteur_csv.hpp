#pragma once

#include <string>
#include <vector>

namespace uin::examens {

// Role : lit un fichier CSV dont le separateur est le point-virgule.
// Invariant : un fichier illisible lance ErreurFichier ; jamais de donnees partielles.
class LecteurCsv {
public:
    [[nodiscard]] static std::vector<std::string> lireLignes(const std::string& fichier);
    [[nodiscard]] static std::vector<std::string> decouper(const std::string& ligne);
};

}  // namespace uin::examens
