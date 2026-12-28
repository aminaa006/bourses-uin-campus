#include "uincampus/bourses/criteres.hpp"
#include <filesystem>
#include <iostream>
#include <string>

#include "uincampus/bourses/conversion_csv.hpp"
#include "uincampus/bourses/programme.hpp"

using uin::bourses::Demande;
using uin::bourses::Dossier;
using uin::bourses::GestionnaireBourses;
using uin::bourses::Montant;
using uin::bourses::Programme;
using uin::bourses::chargerGestionnaire;
using uin::bourses::creerCriteres;
using uin::bourses::sauvegarderGestionnaire;

int main() {
    const std::string dossier = "/tmp/uin_bourses_test_csv";
    std::filesystem::create_directories(dossier);

    GestionnaireBourses g;
    Programme p{"B1", "Bourse test", Montant{50000}, Montant{100000}, "2026-2027"};
    for (const auto& c : creerCriteres("moyenne=12|pieces")) {
        p.ajouterCritere(c);
    }
    p.ouvrir();
    g.ajouterProgramme(p);

    Dossier d1{"UIN1", 15.5, 60, Montant{50000}, true};
    Dossier d2{"UIN2", 14.0, 60, Montant{50000}, true};
    Dossier d3{"UIN3", 15.0, 60, Montant{50000}, true};
    g.ajouterDemande(Demande{"D1", d1, "B1", "2026-12-01"});
    g.ajouterDemande(Demande{"D2", d2, "B1", "2026-12-02"});
    g.ajouterDemande(Demande{"D3", d3, "B1", "2026-12-03"});

    for (const auto& id : {"D1", "D2", "D3"}) {
        g.evaluerDemande(id);
    }
    g.selectionnerDemandes("B1");
    g.genererEcheancier("D1", 2);

    const long long budgetAvant = g.budgetRestant("B1").valeur();
    const std::size_t retenuesAvant = g.demandesRetenues().size();

    const bool okSave = sauvegarderGestionnaire(g, dossier);

    GestionnaireBourses g2;
    const bool okLoad = chargerGestionnaire(g2, dossier);

    const long long budgetApres = g2.budgetRestant("B1").valeur();
    const std::size_t retenuesApres = g2.demandesRetenues().size();
    const std::size_t criteresApres =
        g2.programmes().empty() ? std::size_t{0} : g2.programmes()[0].criteres().size();

    std::cout << "Sauvegarde: " << okSave << ", Chargement: " << okLoad << '\n';
    std::cout << "Budget avant=" << budgetAvant << ", apres=" << budgetApres << '\n';
    std::cout << "Retenues avant=" << retenuesAvant << ", apres=" << retenuesApres << '\n';
    std::cout << "Criteres recharges=" << criteresApres
              << ", Echeances=" << g2.echeances().size() << '\n';

    const bool ok = okSave && okLoad
        && (budgetAvant == budgetApres)
        && (retenuesAvant == retenuesApres)
        && (criteresApres == std::size_t{2})
        && (g2.echeances().size() == std::size_t{2});

    std::cout << (ok ? "TEST OK" : "TEST ECHEC") << '\n';
    return ok ? 0 : 1;
}
