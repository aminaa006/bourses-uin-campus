#include <iostream>
#include <memory>
#include <vector>

#include "uincampus/bourses/programme.hpp"

using namespace uin::bourses;

class CritereMoyenne : public Critere {
public:
    explicit CritereMoyenne(double seuil) : seuil_{seuil} {}
    bool estSatisfait(const Dossier& d) const override { return d.moyenne >= seuil_; }
    std::string description() const override { return "moyenne >= " + std::to_string(seuil_); }
private:
    double seuil_;
};

class CriterePieces : public Critere {
public:
    bool estSatisfait(const Dossier& d) const override { return d.piecesCompletes; }
    std::string description() const override { return "pieces completes"; }
};

int main() {
    GestionnaireBourses g;

    Programme p{"BOURSE-EXC", "Bourse excellence", Montant{50000},
                Montant{100000}, "2026-2027"};
    p.ajouterCritere(std::make_shared<CritereMoyenne>(12.0));
    p.ajouterCritere(std::make_shared<CriterePieces>());
    p.ouvrir();
    g.ajouterProgramme(p);

    Dossier d1{"UIN-2026-001", 15.5, 60, Montant{80000}, true};
    Dossier d2{"UIN-2026-002", 14.0, 60, Montant{50000}, true};
    Dossier d3{"UIN-2026-003", 15.5, 60, Montant{50000}, true};
    Dossier d4{"UIN-2026-004", 10.0, 60, Montant{40000}, true};

    g.ajouterDemande(Demande{"D1", d1, "BOURSE-EXC", "2026-12-01"});
    g.ajouterDemande(Demande{"D2", d2, "BOURSE-EXC", "2026-12-02"});
    g.ajouterDemande(Demande{"D3", d3, "BOURSE-EXC", "2026-12-03"});
    g.ajouterDemande(Demande{"D4", d4, "BOURSE-EXC", "2026-12-04"});

    for (const auto& id : {"D1", "D2", "D3", "D4"}) {
        auto r = g.evaluerDemande(id);
        std::cout << id << " -> eligible=" << std::boolalpha << r.eligible()
                  << ", score=" << r.score();
        if (r.motif()) std::cout << ", motif=" << *r.motif();
        std::cout << '\n';
    }

    auto classement = g.classerDemandes("BOURSE-EXC");
    std::cout << "Classement :";
    for (const auto& id : classement) std::cout << ' ' << id;
    std::cout << '\n';

    auto attribs = g.attribuerBourses("BOURSE-EXC");
    std::cout << "Attributions (" << attribs.size() << ") :\n";
    for (const auto& a : attribs) {
        std::cout << "  rang " << a.rang() << " : " << a.matricule()
                  << " -> " << a.montantAttribue() << '\n';
    }
    std::cout << "Budget restant : " << g.budgetRestant("BOURSE-EXC") << '\n';

    // 1) Versement valide sur une demande attribuée (D2)
    g.enregistrerVersement("D2", Montant{20000}, "2026-12-10", "VIR-001");

    // 2) Cas d'erreur : versement supérieur au reste dû (reste 30000)
    try {
        g.enregistrerVersement("D2", Montant{40000}, "2026-12-11");
        std::cout << "ERREUR : versement trop eleve accepte !\n";
    } catch (const ErreurBourses& e) {
        std::cout << "Refus correct (depassement) : " << e.what() << '\n';
    }

    // 3) Cas d'erreur : versement sur une demande non attribuée (D1)
    try {
        g.enregistrerVersement("D1", Montant{10000}, "2026-12-12");
        std::cout << "ERREUR : versement sur D1 non attribuee accepte !\n";
    } catch (const ErreurBourses& e) {
        std::cout << "Refus correct (non attribuee) : " << e.what() << '\n';
    }

    return 0;
}
