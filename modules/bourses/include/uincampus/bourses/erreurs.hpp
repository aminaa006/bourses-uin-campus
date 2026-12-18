#pragma once

#include <stdexcept>
#include <string>

namespace uin::bourses {

/// Erreur métier du module Bourses (demande invalide, programme inconnu,
/// budget insuffisant...).
/// Invariant : aucun état propre ; le message décrit l'erreur.
class ErreurBourses : public std::runtime_error {
  public:
    explicit ErreurBourses(const std::string& message) : std::runtime_error{message} {}
};

} // namespace uin::bourses
