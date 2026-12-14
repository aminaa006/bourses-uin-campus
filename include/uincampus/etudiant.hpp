#pragma once

#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

/// Identité civile d'un étudiant (agrégat : à initialiser avec des initialiseurs désignés).
/// Le matricule est un type fort : il est forcément bien formé.
struct Identite {
    Matricule matricule;
    std::string nom;
    std::string prenom;
};

/// Note obtenue par un étudiant dans une UE.
struct ResultatUE {
    UE ue;
    Note note;
};

/// Étudiant inscrit à l'UIN. Entité : pas de comparaisons.
/// Invariants : ceux de Personne ; au plus un résultat par code d'UE.
class Etudiant : public Personne {
  public:
    /// @throws std::invalid_argument si le nom ou le prénom est vide
    explicit Etudiant(Identite identite);

    /// Étudiant et ses premiers résultats (un résultat en double remplace le précédent).
    /// @throws std::invalid_argument si l'identité est invalide
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] std::string_view statut() const override { return "Étudiant"; }

    [[nodiscard]] const Matricule& matricule() const { return matricule_; }
    // nom(), prenom(), nomComplet() : hérités de Personne

    /// Enregistre la note obtenue dans une UE (remplace la note si l'UE est déjà présente).
    void enregistrerResultat(UE ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }

    /// Résultat dont la note est la plus haute (le premier en cas d'égalité).
    /// @pre aDesResultats()
    [[nodiscard]] const ResultatUE& meilleurResultat() const;

    /// Moyenne pondérée par les coefficients des UE.
    /// @pre aDesResultats()
    [[nodiscard]] double moyenne() const;

    /// Somme des crédits des UE validées.
    [[nodiscard]] int creditsObtenus() const;

    /// Somme des crédits de toutes les UE présentes dans les résultats.
    [[nodiscard]] int creditsInscrits() const;

    /// @pre aDesResultats()
    [[nodiscard]] Mention mention() const;

  private:
    Matricule matricule_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
