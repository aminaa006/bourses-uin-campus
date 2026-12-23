#include "uincampus/bourses/versement.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace uin::bourses {

Versement::Versement(std::string idEtudiant, Montant montant, std::string date)
    : idEtudiant_(std::move(idEtudiant)),
      montant_(montant),
      date_(std::move(date)) {
    if (idEtudiant_.empty()) {
        throw std::invalid_argument("L'identifiant de l'etudiant ne peut pas etre vide.");
    }
    if (date_.empty()) {
        throw std::invalid_argument("La date du versement ne peut pas etre vide.");
    }
    if (montant_.valeur() == 0) {
        throw std::invalid_argument("Le montant du versement doit etre strictement positif.");
    }
}

void Versement::marquerEffectue() {
    effectue_ = true;
}

std::ostream& operator<<(std::ostream& flux, const Versement& v) {
    flux << "Versement[etudiant=" << v.idEtudiant_
         << ", montant=" << v.montant_
         << ", date=" << v.date_
         << ", statut=" << (v.effectue_ ? "effectue" : "en_attente") << "]";
    return flux;
}

} // namespace uin::bourses
