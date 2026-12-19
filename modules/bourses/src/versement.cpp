#include "versement.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace uin::bourses {

Versement::Versement(std::string id_etudiant, Montant montant, std::string date)
    : id_etudiant_(std::move(id_etudiant)),
      montant_(montant),
      date_(std::move(date)) {
    if (id_etudiant_.empty()) {
        throw std::invalid_argument("L'identifiant de l'etudiant ne peut pas etre vide.");
    }
    if (date_.empty()) {
        throw std::invalid_argument("La date du versement ne peut pas etre vide.");
    }
    if (montant_.valeur() == 0) {
        throw std::invalid_argument("Le montant du versement doit etre strictement positif.");
    }
}

void Versement::marquer_effectue() {
    effectue_ = true;
}

std::ostream& operator<<(std::ostream& flux, const Versement& v) {
    flux << "Versement[etudiant=" << v.id_etudiant_
         << ", montant=" << v.montant_
         << ", date=" << v.date_
         << ", statut=" << (v.effectue_ ? "effectue" : "en_attente") << "]";
    return flux;
}

} // namespace uin::bourses
