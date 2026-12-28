#pragma once

#include <string>

#include <uincampus/erreurs.hpp>

namespace uin::examens {

// Role : classe mere de toutes les erreurs metier du module.
// Invariant : porte toujours un message (herite de uin::ErreurUIN).
class ErreurExamens : public uin::ErreurUIN {
public:
    explicit ErreurExamens(const std::string& message) : uin::ErreurUIN(message) {}
};

// Role : donnee invalide ou hors limites.
// Invariant : meme que ErreurExamens.
class ErreurValidation : public ErreurExamens {
public:
    explicit ErreurValidation(const std::string& message) : ErreurExamens(message) {}
};

// Role : element absent (matricule, code d'UE...).
// Invariant : meme que ErreurExamens.
class ErreurIntrouvable : public ErreurExamens {
public:
    explicit ErreurIntrouvable(const std::string& message) : ErreurExamens(message) {}
};

// Role : conflit d'horaire ou d'affectation.
// Invariant : meme que ErreurExamens.
class ErreurConflit : public ErreurExamens {
public:
    explicit ErreurConflit(const std::string& message) : ErreurExamens(message) {}
};

// Role : salle trop petite.
// Invariant : meme que ErreurExamens.
class ErreurCapacite : public ErreurExamens {
public:
    explicit ErreurCapacite(const std::string& message) : ErreurExamens(message) {}
};

// Role : etudiant non inscrit a l'UE.
// Invariant : meme que ErreurExamens.
class ErreurInscription : public ErreurExamens {
public:
    explicit ErreurInscription(const std::string& message) : ErreurExamens(message) {}
};

// Role : fichier illisible ou corrompu.
// Invariant : meme que ErreurExamens.
class ErreurFichier : public ErreurExamens {
public:
    explicit ErreurFichier(const std::string& message) : ErreurExamens(message) {}
};

}  // namespace uin::examens
