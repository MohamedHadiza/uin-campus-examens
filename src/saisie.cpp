#include "uincampus/saisie.hpp"
#include "uincampus/erreurs.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <sstream>

namespace uin {
namespace {

[[nodiscard]] std::string lireLigne(std::string_view invite)
{
    std::cout << invite;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        throw SaisieInterrompue{};
    }
    return ligne;
}

} // namespace

std::optional<int> versEntier(std::string_view texte)
{
    const std::string copie{texte};
    std::istringstream flux{copie};
    flux >> std::ws;
    int valeur{};
    char reste{};
    if (!(flux >> valeur)) {
        return std::nullopt;
    }
    flux >> std::ws;
    if (flux.get(reste)) {
        return std::nullopt;
    }
    return valeur;
}

#if defined(__clang__)
std::variant<double, std::string> versReel(std::string_view texte)
#else
std::expected<double, std::string> versReel(std::string_view texte)
#endif
{
    std::string copie{texte};
    const std::size_t debut = copie.find_first_not_of(" \t\r\n");
    if (debut == std::string::npos) {
#if defined(__clang__)
        return std::string{std::format("« {} » n'est pas un nombre (ex. 12.5 ou 12,5)", texte)};
#else
        return std::unexpected(std::format("« {} » n'est pas un nombre (ex. 12.5 ou 12,5)", texte));
#endif
    }
    copie = copie.substr(debut, copie.find_last_not_of(" \t\r\n") - debut + 1);
    std::ranges::replace(copie, ',', '.');
    std::istringstream flux{copie};
    double valeur{};
    char reste{};
    if (!(flux >> valeur) || (flux >> reste)) {
#if defined(__clang__)
        return std::string{std::format("« {} » n'est pas un nombre (ex. 12.5 ou 12,5)", texte)};
#else
        return std::unexpected(std::format("« {} » n'est pas un nombre (ex. 12.5 ou 12,5)", texte));
#endif
    }
    if (!std::isfinite(valeur)) {
#if defined(__clang__)
        return std::string{std::format("« {} » n'est pas un nombre fini", texte)};
#else
        return std::unexpected(std::format("« {} » n'est pas un nombre fini", texte));
#endif
    }
    return valeur;
}

std::string lireTexte(std::string_view invite)
{
    return lireLigne(invite);
}

std::string lireTexteNonVide(std::string_view invite)
{
    while (true) {
        std::string ligne = lireLigne(invite);
        if (ligne.find_first_not_of(" \t\r\n") != std::string::npos) {
            return ligne;
        }
        std::cout << "Ce champ est obligatoire.\n";
    }
}

int lireEntier(std::string_view invite, int min, int max)
{
    while (true) {
        const std::optional<int> valeur = versEntier(lireLigne(invite));
        if (!valeur) {
            std::cout << "Saisie invalide : entrez un nombre entier.\n";
        } else if (*valeur < min || *valeur > max) {
            std::cout << std::format("La valeur doit être comprise entre {} et {}.\n", min, max);
        } else {
            return *valeur;
        }
    }
}

Note lireNote(std::string_view invite)
{
    while (true) {
#if defined(__clang__)
        const std::variant<double, std::string> reel = versReel(lireLigne(invite));
        if (std::holds_alternative<std::string>(reel)) {
            std::cout << std::get<std::string>(reel) << '\n';
            continue;
        }
        const std::variant<Note, std::string> note = Note::essayer(std::get<double>(reel));
        if (std::holds_alternative<Note>(note)) {
            return std::get<Note>(note);
        }
        std::cout << std::get<std::string>(note) << '\n';
#else
        const std::expected<Note, std::string> note =
            versReel(lireLigne(invite)).and_then(Note::essayer);
        if (note) {
            return *note;
        }
        std::cout << note.error() << '\n';
#endif
    }
}

} // namespace uin
