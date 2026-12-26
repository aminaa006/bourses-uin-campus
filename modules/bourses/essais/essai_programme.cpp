#include <iostream>
#include <memory>
#include "uincampus/bourses/programme.hpp"
using namespace uin::bourses;

struct C1 : Critere {
    bool estSatisfait(const Dossier& d) const override { return d.moyenne >= 12.0; }
    std::string description() const override { return "moyenne >= 12"; }
};
struct C2 : Critere {
    bool estSatisfait(const Dossier& d) const override { return d.piecesCompletes; }
    std::string description() const override { return "pieces completes"; }
};

int main() {
    GestionnaireBourses g;
    Programme p{"B1", "Bourse", Montant{50000}, Montant{100000}, "2026-2027"};
    p.ajouterCritere(std::make_shared<C1>());
    p.ajouterCritere(std::make_shared<C2>());
    p.ouvrir();
    g.ajouterProgramme(p);

    g.ajouterDemande(Demande{"D1", {"UIN1", 15.5, 60, Montant{80000}, true}, "B1", "2026-12-01"});
    g.ajouterDemande(Demande{"D2", {"UIN2", 14.0, 60, Montant{50000}, true}, "B1", "2026-12-02"});
    g.ajouterDemande(Demande{"D3", {"UIN3", 15.5, 60, Montant{50000}, true}, "B1", "2026-12-03"});
    g.ajouterDemande(Demande{"D4", {"UIN4", 10.0, 60, Montant{40000}, false}, "B1", "2026-12-04"});

    for (auto id : {"D1","D2","D3","D4"}) {
        auto r = g.evaluerDemande(id);
        std::cout << id << " eligible=" << r.eligible() << " score=" << r.score() << "\n";
    }
    auto ret = g.selectionnerDemandes("B1");
    std::cout << "Retenues:";
    for (auto& id : ret) std::cout << " " << id;
    std::cout << "\nBudget restant: " << g.budgetRestant("B1") << "\n";

    for (auto& e : g.genererEcheancier("D2", 3))
        std::cout << "Mois " << e.mois() << ": " << e.montantPrevu() << "\n";
}
