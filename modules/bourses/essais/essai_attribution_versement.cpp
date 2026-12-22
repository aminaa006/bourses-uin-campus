#include <iostream>
#include <stdexcept>

#include "attribution.hpp"
#include "uincampus/bourses/montant.hpp"
#include "versement.hpp"

int main() {
    using uin::bourses::Attribution;
    using uin::bourses::Montant;
    using uin::bourses::Versement;

    Attribution attr("ETU-2026-001", "Bourse Excellence", Montant(150000));
    Versement v1("ETU-2026-001", Montant(50000), "2026-12-19");

    std::cout << attr << '\n';
    std::cout << "Avant : " << v1 << '\n';

    v1.marquer_effectue();
    std::cout << "Apres : " << v1 << '\n';
    std::cout << "Reste : " << (attr.montant_accorde() - v1.montant()) << '\n';

    // Verification rapide d'un cas invalide (montant nul pour un versement)
    try {
        Versement invalide("ETU-2026-001", Montant(0), "2026-12-20");
    } catch (const std::invalid_argument& e) {
        std::cout << "Exception attendue : " << e.what() << '\n';
    }

    return 0;
}
