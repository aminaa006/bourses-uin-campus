#include "uincampus/bourses/attribution.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace uin::bourses {

Attribution::Attribution(std::string idEtudiant, std::string programme, Montant montantAccorde)
    : idEtudiant_(std::move(idEtudiant)),
      programme_(std::move(programme)),
      montantAccorde_(montantAccorde) {
    if (idEtudiant_.empty()) {
        throw std::invalid_argument("L'identifiant de l'etudiant ne peut pas etre vide.");
    }
    if (programme_.empty()) {
        throw std::invalid_argument("Le nom du programme ne peut pas etre vide.");
    }
    if (montantAccorde_.valeur() <= 0) {
        throw std::invalid_argument("Le montant accorde doit etre strictement positif.");
    }
}

std::ostream& operator<<(std::ostream& flux, const Attribution& a) {
    flux << "Attribution[etudiant=" << a.idEtudiant_
         << ", programme=" << a.programme_
         << ", montant=" << a.montantAccorde_ << "]";
    return flux;
}

} // namespace uin::bourses
