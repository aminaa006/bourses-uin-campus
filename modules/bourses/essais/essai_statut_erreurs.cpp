#include <iostream>

#include "uincampus/bourses/erreurs.hpp"
#include "uincampus/bourses/statut.hpp"

int main()
{
    using uin::bourses::ErreurBourses;
    using uin::bourses::libelle;
    using uin::bourses::StatutDemande;

    std::cout << libelle(StatutDemande::EnAttente) << '\n';
    std::cout << libelle(StatutDemande::Acceptee) << '\n';
    std::cout << libelle(StatutDemande::Refusee) << '\n';
    try {
        throw ErreurBourses("Programme inconnu : Excellence");
    } catch (const std::runtime_error& e) {
        std::cout << "Erreur attrapée : " << e.what() << '\n';
    }
}
