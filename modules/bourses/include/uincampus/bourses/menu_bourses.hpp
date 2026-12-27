#pragma once

#include <functional>
#include <iosfwd>

namespace uin::bourses {

/// @brief Codes de retour du menu console alignes sur les conventions du socle.
/// Invariant : 0 = succes, 1 = erreur, 2 = saisie interrompue (EOF / Ctrl+D).
enum class CodeSortieMenu {
    Succes = 0,
    Erreur = 1,
    EntreeInterrompue = 2
};

/// @brief Actions injectables du menu console pour le module Bourses (Sujet 7).
/// Invariant : chaque rappel retourne true en cas de succes, false sinon.
/// Note : l'echeancier couvre l'attribution et le versement (echeances.csv).
struct ActionsMenuBourses {
    std::function<bool()> definir_programme;
    std::function<bool()> deposer_demande;
    std::function<bool()> evaluer_demandes;
    std::function<bool()> classer_et_retenir;
    std::function<bool()> generer_echeancier;
    std::function<bool()> afficher_rapport;
    std::function<bool()> sauvegarder_csv;
    std::function<bool()> charger_csv;
};

/// @brief Execute la boucle interactive du menu console.
/// @pre entree et sortie sont des flux valides.
/// @throws Ne laisse pas echapper d'exception vers l'appelant.
[[nodiscard]] CodeSortieMenu executer_menu_bourses(std::istream& entree,
                                                   std::ostream& sortie,
                                                   const ActionsMenuBourses& actions);

} // namespace uin::bourses
