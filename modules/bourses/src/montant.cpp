#include "uincampus/bourses/montant.hpp"

#include <ostream>
#include <stdexcept>

namespace uin::bourses {

Montant::Montant(long long valeur) : valeur_{valeur}
{
    if (valeur_ < 0) {
        throw std::invalid_argument("Montant : la valeur ne peut pas être négative");
    }
}

Montant operator+(const Montant& a, const Montant& b)
{
    return Montant{a.valeur_ + b.valeur_};
}

Montant operator-(const Montant& a, const Montant& b)
{
    // Le constructeur lève déjà l'exception si le résultat est négatif.
    return Montant{a.valeur_ - b.valeur_};
}

bool operator<(const Montant& a, const Montant& b) { return a.valeur_ < b.valeur_; }
bool operator==(const Montant& a, const Montant& b) { return a.valeur_ == b.valeur_; }

std::ostream& operator<<(std::ostream& flux, const Montant& m)
{
    return flux << m.valeur_ << " FCFA";
}

} // namespace uin::bourses
