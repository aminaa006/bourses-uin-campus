#include <istream>
#include "uincampus/bourses/menu_bourses.hpp"

#include <exception>
#include <limits>
#include <ostream>
#include <string>

namespace uin::bourses {
namespace {

void afficher_menu(std::ostream& sortie) {
    sortie << "\n=== Bourses et aides sociales (Menu console) ===\n"
           << "1. Definir un programme\n"
           << "2. Deposer une demande\n"
           << "3. Evaluer\n"
           << "4. Classer et retenir\n"
           << "5. Generer l'echeancier (attribution / versement)\n"
           << "6. Afficher le rapport\n"
           << "7. Sauvegarder (CSV)\n"
           << "8. Charger (CSV)\n"
           << "0. Quitter\n"
           << "Choix : ";
}

void vider_fin_de_ligne(std::istream& entree) {
    entree.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool executer_action(std::ostream& sortie,
                     const std::function<bool()>& action,
                     const char* nom) {
    if (!action) {
        sortie << "[Info] Action '" << nom << "' non encore branchee.\n";
        return true;
    }

    try {
        if (!action()) {
            sortie << "[Erreur] Echec de l'action '" << nom << "'.\n";
            return false;
        }
    } catch (const std::exception& ex) {
        sortie << "[Erreur] Exception lors de '" << nom << "' : " << ex.what() << "\n";
        return false;
    }
    return true;
}

} // namespace

CodeSortieMenu executer_menu_bourses(std::istream& entree,
                                     std::ostream& sortie,
                                     const ActionsMenuBourses& actions) {
    while (true) {
        afficher_menu(sortie);

        int choix = -1;
        if (!(entree >> choix)) {
            if (entree.eof()) {
                sortie << "\n[Info] Fin de saisie detectee (EOF).\n";
                return CodeSortieMenu::EntreeInterrompue;
            }
            entree.clear();
            vider_fin_de_ligne(entree);
            sortie << "[Erreur] Saisie invalide ('abc' ou texte) : entrez un nombre entre 0 et 8.\n";
            continue;
        }

        vider_fin_de_ligne(entree);

        switch (choix) {
            case 0:
                sortie << "Fermeture du menu.\n";
                return CodeSortieMenu::Succes;
            case 1:
                static_cast<void>(executer_action(sortie, actions.definir_programme,
                                                  "definir un programme"));
                break;
            case 2:
                static_cast<void>(executer_action(sortie, actions.deposer_demande,
                                                  "deposer une demande"));
                break;
            case 3:
                static_cast<void>(executer_action(sortie, actions.evaluer_demandes,
                                                  "evaluer"));
                break;
            case 4:
                static_cast<void>(executer_action(sortie, actions.classer_et_retenir,
                                                  "classer et retenir"));
                break;
            case 5:
                static_cast<void>(executer_action(sortie, actions.generer_echeancier,
                                                  "generer l'echeancier"));
                break;
            case 6:
                static_cast<void>(executer_action(sortie, actions.afficher_rapport,
                                                  "afficher le rapport"));
                break;
            case 7:
                static_cast<void>(executer_action(sortie, actions.sauvegarder_csv,
                                                  "sauvegarder"));
                break;
            case 8:
                static_cast<void>(executer_action(sortie, actions.charger_csv,
                                                  "charger"));
                break;
            default:
                sortie << "[Erreur] Choix hors limites : entrez un nombre entre 0 et 8.\n";
                break;
        }
    }
}

} // namespace uin::bourses
