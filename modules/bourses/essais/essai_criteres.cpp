#include <iostream>
#include <memory>
#include <vector>

#include "uincampus/bourses/criteres.hpp"
#include "uincampus/bourses/dossier.hpp"
#include "uincampus/bourses/erreurs.hpp"

namespace {

void afficher(const std::vector<std::unique_ptr<uin::bourses::Critere>>& criteres,
              const uin::bourses::Dossier& dossier)
{
    for (const auto& c : criteres) {
        std::cout << c->description() << " -> " << std::boolalpha
                  << c->estSatisfait(dossier) << '\n';
    }
}

} // namespace

int main()
{
    using uin::bourses::Critere;
    using uin::bourses::CritereAdministratif;
    using uin::bourses::CritereCredits;
    using uin::bourses::CritereMoyenne;
    using uin::bourses::CritereSocial;
    using uin::bourses::Dossier;
    using uin::bourses::ErreurBourses;
    using uin::bourses::Montant;

    std::vector<std::unique_ptr<Critere>> criteres;
    criteres.push_back(std::make_unique<CritereMoyenne>(12.0));
    criteres.push_back(std::make_unique<CritereCredits>(30));
    criteres.push_back(std::make_unique<CritereSocial>(Montant{80000}));
    criteres.push_back(std::make_unique<CritereAdministratif>());

    const Dossier limite{"UIN-2026-001", 12.0, 30, Montant{80000}, true};
    const Dossier refuse{"UIN-2026-002", 11.9, 29, Montant{80001}, false};

    std::cout << "--- dossier a la limite ---\n";
    afficher(criteres, limite);
    std::cout << "--- dossier refuse ---\n";
    afficher(criteres, refuse);

    try {
        const CritereMoyenne invalide{25.0};
        std::cout << "ERREUR : " << invalide.description() << '\n';
    } catch (const ErreurBourses& e) {
        std::cout << "Refus correct : " << e.what() << '\n';
    }
        const auto recrees = uin::bourses::creerCriteres("moyenne=14|credits=30|revenu=80000|pieces");
    std::cout << "texte : " << uin::bourses::criteresVersTexte(recrees) << '\n';
    std::cout << "nombre : " << recrees.size() << '\n';
    try {
        static_cast<void>(uin::bourses::creerCritere("banane"));
    } catch (const ErreurBourses& e) {
        std::cout << "Refus correct : " << e.what() << '\n';
    }
}