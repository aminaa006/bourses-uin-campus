#include "uincampus/bourses/menu_bourses.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace {

bool verifier_cas(const char* nom, bool condition) {
    std::cout << "[" << nom << "] " << (condition ? "PASS" : "FAIL") << '\n';
    return condition;
}

} // namespace

int main() {
    int appels = 0;
    uin::bourses::ActionsMenuBourses actions{
        .definir_programme = [&]() { ++appels; return true; },
        .deposer_demande = [&]() { ++appels; return true; },
        .evaluer_demandes = [&]() { ++appels; return true; },
        .classer_et_retenir = [&]() { ++appels; return true; },
        .generer_echeancier = [&]() { ++appels; return true; },
        .afficher_rapport = [&]() { ++appels; return true; },
        .sauvegarder_csv = [&]() { ++appels; return true; },
        .charger_csv = [&]() { ++appels; return true; },
    };

    bool tout_ok = true;

    {
        appels = 0;
        std::istringstream entree("abc\n0\n");
        std::ostringstream sortie;
        const auto code = uin::bourses::executer_menu_bourses(entree, sortie, actions);
        tout_ok = verifier_cas("CAS 1 abc -> 0",
                               code == uin::bourses::CodeSortieMenu::Succes &&
                                   sortie.str().find("Saisie invalide") != std::string::npos &&
                                   appels == 0) &&
                  tout_ok;
    }

    {
        appels = 0;
        std::istringstream entree("42\n-3\n0\n");
        std::ostringstream sortie;
        const auto code = uin::bourses::executer_menu_bourses(entree, sortie, actions);
        tout_ok = verifier_cas("CAS 2 hors limites",
                               code == uin::bourses::CodeSortieMenu::Succes &&
                                   sortie.str().find("hors limites") != std::string::npos &&
                                   appels == 0) &&
                  tout_ok;
    }

    {
        appels = 0;
        std::istringstream entree("1\n2\n3\n4\n5\n6\n7\n8\n0\n");
        std::ostringstream sortie;
        const auto code = uin::bourses::executer_menu_bourses(entree, sortie, actions);
        tout_ok = verifier_cas("CAS 3 parcours 1..8",
                               code == uin::bourses::CodeSortieMenu::Succes && appels == 8) &&
                  tout_ok;
    }

    {
        appels = 0;
        std::istringstream entree("1\n");
        std::ostringstream sortie;
        const auto code = uin::bourses::executer_menu_bourses(entree, sortie, actions);
        tout_ok = verifier_cas("CAS 4 EOF",
                               code == uin::bourses::CodeSortieMenu::EntreeInterrompue &&
                                   appels == 1) &&
                  tout_ok;
    }

    {
        uin::bourses::ActionsMenuBourses actions_vides{};
        std::istringstream entree("5\n0\n");
        std::ostringstream sortie;
        const auto code = uin::bourses::executer_menu_bourses(entree, sortie, actions_vides);
        tout_ok = verifier_cas("CAS 5 action absente",
                               code == uin::bourses::CodeSortieMenu::Succes &&
                                   sortie.str().find("non encore branchee") != std::string::npos) &&
                  tout_ok;
    }

    return tout_ok ? 0 : 1;
}
