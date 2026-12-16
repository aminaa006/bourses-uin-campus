#pragma once

#include <iosfwd>

namespace uin::bourses {

/// Somme d'argent entière (en FCFA), jamais négative.
/// Invariant : valeur() >= 0.
class Montant {
  public:
    /// @throws std::invalid_argument si valeur < 0
    explicit Montant(long long valeur = 0);

    [[nodiscard]] long long valeur() const { return valeur_; }

    friend Montant operator+(const Montant& a, const Montant& b);

    /// @throws std::invalid_argument si le résultat serait négatif
    friend Montant operator-(const Montant& a, const Montant& b);

    friend bool operator<(const Montant& a, const Montant& b);
    friend bool operator==(const Montant& a, const Montant& b);

    friend std::ostream& operator<<(std::ostream& flux, const Montant& m);

  private:
    long long valeur_;
};

} // namespace uin::bourses
