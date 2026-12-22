#include "attribution.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace uin::bourses {

Attribution::Attribution(std::string id_etudiant, std::string programme, Montant montant_accorde)
    : id_etudiant_(std::move(id_etudiant)),
      programme_(std::move(programme)),
      montant_accorde_(montant_accorde) {
    if (id_etudiant_.empty()) {
        throw std::invalid_argument("L'identifiant de l'etudiant ne peut pas etre vide.");
    }
    if (programme_.empty()) {
        throw std::invalid_argument("Le nom du programme ne peut pas etre vide.");
    }
}

std::ostream& operator<<(std::ostream& flux, const Attribution& a) {
    flux << "Attribution[etudiant=" << a.id_etudiant_
         << ", programme=" << a.programme_
         << ", montant=" << a.montant_accorde_ << "]";
    return flux;
}

} // namespace uin::bourses
