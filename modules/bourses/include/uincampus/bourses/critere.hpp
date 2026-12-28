#pragma once

#include <string>

namespace uin::bourses {

struct Dossier;

/// Règle d'éligibilité à une aide : classe de base abstraite.
/// Invariant : aucun état propre ; chaque classe dérivée évalue un dossier
/// selon sa propre règle.
class Critere {
  public:
    virtual ~Critere() = default;

    /// Vrai si le dossier satisfait le critère.
    [[nodiscard]] virtual bool estSatisfait(const Dossier& dossier) const = 0;

    /// Texte qui décrit le critère (ex. moyenne >= 10), pour les messages.
    [[nodiscard]] virtual std::string description() const = 0;

    /// Texte du critère pour le fichier CSV (ex. moyenne=14).
    /// Par défaut, la description ; les critères concrets le redéfinissent.
    [[nodiscard]] virtual std::string versTexte() const { return description(); }
};

} // namespace uin::bourses