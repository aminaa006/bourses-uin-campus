#include <iostream>
#include <memory>
#include <sstream>
#include "uincampus/bourses/programme.hpp"

using uin::bourses::Critere;
using uin::bourses::Demande;
using uin::bourses::Dossier;
using uin::bourses::ErreurBourses;
using uin::bourses::GestionnaireBourses;
using uin::bourses::Montant;
using uin::bourses::Programme;

class CritereMoyenneTest : public Critere {
    double seuil_;
public:
    explicit CritereMoyenneTest(double s) : seuil_{s} {}
    bool estSatisfait(const Dossier& d) const override { return d.moyenne >= seuil_; }
    std::string description() const override {
        std::ostringstream oss;
        oss << "moyenne >= " << seuil_;
        return oss.str();
    }
};

class CriterePiecesTest : public Critere {
public:
    bool estSatisfait(const Dossier& d) const override { return d.piecesCompletes; }
    std::string description() const override { return "pièces complètes"; }
};

int main() {
    GestionnaireBourses g;
    Programme p{"BOURSE-EXC", "Bourse excellence", Montant{50000}, Montant{100000}, "2026-2027"};
    p.ajouterCritere(std::make_shared<CritereMoyenneTest>(12.0));
    p.ajouterCritere(std::make_shared<CriterePiecesTest>());
    p.ouvrir();
    g.ajouterProgramme(p);

    // D1, D2, D3 : même revenu 50000 pour tester l'égalité à trois
    g.ajouterDemande(Demande{"D1", {"UIN-001", 15.5, 60, Montant{50000}, true}, "BOURSE-EXC", "2026-12-01"});
    g.ajouterDemande(Demande{"D2", {"UIN-002", 14.0, 60, Montant{50000}, true}, "BOURSE-EXC", "2026-12-02"});
    g.ajouterDemande(Demande{"D3", {"UIN-003", 15.5, 60, Montant{50000}, true}, "BOURSE-EXC", "2026-12-03"});
    // D4 : échoue sur DEUX critères (moyenne < 12 ET pièces incomplètes)
    g.ajouterDemande(Demande{"D4", {"UIN-004", 10.0, 60, Montant{40000}, false}, "BOURSE-EXC", "2026-12-04"});
    // D5 : limite exacte moyenne == 12.0 -> doit être éligible
    g.ajouterDemande(Demande{"D5", {"UIN-005", 12.0, 60, Montant{60000}, true}, "BOURSE-EXC", "2026-12-05"});

    for (const auto& id : {"D1", "D2", "D3", "D4", "D5"}) {
        auto r = g.evaluerDemande(id);
        std::cout << id << " eligible=" << std::boolalpha << r.eligible()
                  << " score=" << r.score();
        for (const auto& c : r.criteresNonSatisfaits()) {
            std::cout << " [KO: " << c << "]";
        }
        std::cout << '\n';
    }

    auto classement = g.classerDemandes("BOURSE-EXC");
    std::cout << "Classement :";
    for (const auto& id : classement) std::cout << ' ' << id;
    std::cout << '\n';

    auto ret = g.selectionnerDemandes("BOURSE-EXC");
    std::cout << "Retenues (" << ret.size() << ") :";
    for (const auto& id : ret) std::cout << ' ' << id;
    std::cout << "\nBudget restant : " << g.budgetRestant("BOURSE-EXC") << '\n';

    for (const auto& e : g.genererEcheancier("D2", 3)) {
        std::cout << "Mois " << e.mois() << " : " << e.montantPrevu() << '\n';
    }

    try {
        g.genererEcheancier("D4", 2);
        std::cout << "ERREUR : echeancier sur D4 refusee accepte\n";
    } catch (const ErreurBourses& e) {
        std::cout << "Refus correct (echeancier D4) : " << e.what() << '\n';
    }

    Demande dt{"D9", {"UIN-009", 15.0, 60, Montant{50000}, true}, "BOURSE-EXC", "2026-12-09"};
    dt.changerStatut(uin::bourses::StatutDemande::Refusee);
    try {
        dt.changerStatut(uin::bourses::StatutDemande::Acceptee);
        std::cout << "ERREUR : statut final modifie\n";
    } catch (const ErreurBourses& e) {
        std::cout << "Refus correct (statut final) : " << e.what() << '\n';
    }

    return 0;
}
