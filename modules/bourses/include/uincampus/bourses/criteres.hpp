#pragma once

#include <memory>
#include <string>
#include <vector>

#include "uincampus/bourses/critere.hpp"
#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

/// Critère académique : moyenne générale minimale.
/// Invariant : 0 <= seuil <= 20.
class CritereMoyenne : public Critere {
  public:
    /// @throws ErreurBourses si le seuil n'est pas entre 0 et 20
    explicit CritereMoyenne(double seuil);

    [[nodiscard]] bool estSatisfait(const Dossier& dossier) const override;
    [[nodiscard]] std::string description() const override;
    [[nodiscard]] std::string versTexte() const override;

  private:
    double seuil_;
};

/// Critère académique : nombre minimal de crédits validés.
/// Invariant : minimum >= 0.
class CritereCredits : public Critere {
  public:
    /// @throws ErreurBourses si minimum < 0
    explicit CritereCredits(int minimum);

    [[nodiscard]] bool estSatisfait(const Dossier& dossier) const override;
    [[nodiscard]] std::string description() const override;
    [[nodiscard]] std::string versTexte() const override;

  private:
    int minimum_;
};

/// Critère social : revenu familial maximal (le plafond lui-même est accepté).
/// Invariant : le plafond est un Montant, donc toujours >= 0.
class CritereSocial : public Critere {
  public:
    explicit CritereSocial(Montant revenuMax);

    [[nodiscard]] bool estSatisfait(const Dossier& dossier) const override;
    [[nodiscard]] std::string description() const override;
    [[nodiscard]] std::string versTexte() const override;

  private:
    Montant revenuMax_;
};

/// Critère administratif : les pièces du dossier sont complètes.
/// Invariant : aucun état propre.
class CritereAdministratif : public Critere {
  public:
    [[nodiscard]] bool estSatisfait(const Dossier& dossier) const override;
    [[nodiscard]] std::string description() const override;
    [[nodiscard]] std::string versTexte() const override;
};

/// Recrée un critère à partir de son texte : moyenne=14, credits=30, revenu=80000 ou pieces.
/// @throws ErreurBourses si le texte n'est pas reconnu
[[nodiscard]] std::shared_ptr<Critere> creerCritere(const std::string& texte);

/// Recrée une liste de critères à partir d'un texte séparé par | (ex. moyenne=14|pieces).
[[nodiscard]] std::vector<std::shared_ptr<Critere>> creerCriteres(const std::string& texte);

/// Écrit une liste de critères en texte séparé par |.
[[nodiscard]] std::string criteresVersTexte(const std::vector<std::shared_ptr<Critere>>& criteres);

} // namespace uin::bourses