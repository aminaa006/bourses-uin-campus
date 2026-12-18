#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "uincampus/bourses/critere.hpp"
#include "uincampus/bourses/dossier.hpp"
#include "uincampus/bourses/erreurs.hpp"
#include "uincampus/bourses/montant.hpp"
#include "uincampus/bourses/statut.hpp"

namespace uin::bourses {

/// Programme de bourse ou d'aide sociale.
/// Invariant : code, nom et annee non vides ; montantUnitaire > 0 ; budgetTotal >= montantUnitaire.
class Programme {
public:
    Programme(std::string code, std::string nom, Montant montantUnitaire,
              Montant budgetTotal, std::string anneeAcademique);

    [[nodiscard]] const std::string& code() const noexcept { return code_; }
    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }
    [[nodiscard]] Montant montantUnitaire() const noexcept { return montantUnitaire_; }
    [[nodiscard]] Montant budgetTotal() const noexcept { return budgetTotal_; }
    [[nodiscard]] const std::string& anneeAcademique() const noexcept { return anneeAcademique_; }
    [[nodiscard]] bool estOuvert() const noexcept { return ouvert_; }

    void ouvrir() noexcept { ouvert_ = true; }
    void cloturer() noexcept { ouvert_ = false; }

    void ajouterCritere(std::shared_ptr<Critere> critere);
    [[nodiscard]] const std::vector<std::shared_ptr<Critere>>& criteres() const noexcept {
        return criteres_;
    }

private:
    std::string code_;
    std::string nom_;
    Montant montantUnitaire_;
    Montant budgetTotal_;
    std::string anneeAcademique_;
    bool ouvert_{false};
    std::vector<std::shared_ptr<Critere>> criteres_;
};

/// Demande de bourse déposée par un étudiant (référencé par son matricule).
/// Invariant : id, codeProgramme, dateSoumission et dossier.matricule non vides.
class Demande {
public:
    Demande(std::string id, Dossier dossier, std::string codeProgramme,
            std::string dateSoumission);

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const Dossier& dossier() const noexcept { return dossier_; }
    [[nodiscard]] const std::string& codeProgramme() const noexcept { return codeProgramme_; }
    [[nodiscard]] const std::string& dateSoumission() const noexcept { return dateSoumission_; }
    [[nodiscard]] StatutDemande statut() const noexcept { return statut_; }

    void changerStatut(StatutDemande nouveau) noexcept { statut_ = nouveau; }

private:
    std::string id_;
    Dossier dossier_;
    std::string codeProgramme_;
    std::string dateSoumission_;
    StatutDemande statut_{StatutDemande::EnAttente};
};

/// Résultat de l'évaluation d'une demande selon les critères d'un programme.
/// Invariant : si eligible == false, un motif est obligatoire.
class ResultatEvaluation {
public:
    ResultatEvaluation(std::string idDemande, bool eligible, int score,
                       std::optional<std::string> motif = std::nullopt);

    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] bool eligible() const noexcept { return eligible_; }
    [[nodiscard]] int score() const noexcept { return score_; }
    [[nodiscard]] const std::optional<std::string>& motif() const noexcept { return motif_; }

private:
    std::string idDemande_;
    bool eligible_;
    int score_;
    std::optional<std::string> motif_;
};

/// Décision d'attribuer un montant à un étudiant dans le cadre d'un programme.
/// Invariant : montantAttribue > 0 ; rang >= 1.
class Attribution {
public:
    Attribution(std::string idDemande, std::string codeProgramme, std::string matricule,
                Montant montantAttribue, std::size_t rang);

    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] const std::string& codeProgramme() const noexcept { return codeProgramme_; }
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] Montant montantAttribue() const noexcept { return montantAttribue_; }
    [[nodiscard]] std::size_t rang() const noexcept { return rang_; }
    [[nodiscard]] bool estAnnulee() const noexcept { return annulee_; }

    void annuler() noexcept { annulee_ = true; }

private:
    std::string idDemande_;
    std::string codeProgramme_;
    std::string matricule_;
    Montant montantAttribue_;
    std::size_t rang_;
    bool annulee_{false};
};

/// Versement effectif lié à une attribution.
/// Invariant : montantVerse > 0 ; date non vide.
class Versement {
public:
    Versement(std::string idDemande, Montant montantVerse, std::string date,
              std::optional<std::string> reference = std::nullopt);

    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] Montant montantVerse() const noexcept { return montantVerse_; }
    [[nodiscard]] const std::string& date() const noexcept { return date_; }
    [[nodiscard]] const std::optional<std::string>& reference() const noexcept { return reference_; }

private:
    std::string idDemande_;
    Montant montantVerse_;
    std::string date_;
    std::optional<std::string> reference_;
};

/// Service central de gestion des bourses : programmes, demandes, évaluation,
/// classement, budget, égalités et versements.
/// Invariant : aucun doublon de code programme ni d'id demande ;
/// la somme des attributions actives ne dépasse jamais le budget total d'un programme.
class GestionnaireBourses {
public:
    void ajouterProgramme(Programme programme);
    void ajouterDemande(Demande demande);

    [[nodiscard]] std::optional<Programme> trouverProgramme(const std::string& code) const;
    [[nodiscard]] std::optional<Demande> trouverDemande(const std::string& id) const;

    ResultatEvaluation evaluerDemande(const std::string& idDemande);
    [[nodiscard]] std::vector<std::string> classerDemandes(const std::string& codeProgramme) const;
    std::vector<Attribution> attribuerBourses(const std::string& codeProgramme);

    void enregistrerVersement(const std::string& idDemande, Montant montant,
                              const std::string& date,
                              std::optional<std::string> reference = std::nullopt);

    [[nodiscard]] Montant budgetRestant(const std::string& codeProgramme) const;

    [[nodiscard]] const std::vector<Programme>& programmes() const noexcept { return programmes_; }
    [[nodiscard]] const std::vector<Demande>& demandes() const noexcept { return demandes_; }
    [[nodiscard]] const std::vector<ResultatEvaluation>& evaluations() const noexcept { return evaluations_; }
    [[nodiscard]] const std::vector<Attribution>& attributions() const noexcept { return attributions_; }
    [[nodiscard]] const std::vector<Versement>& versements() const noexcept { return versements_; }

private:
    std::vector<Programme> programmes_;
    std::vector<Demande> demandes_;
    std::vector<ResultatEvaluation> evaluations_;
    std::vector<Attribution> attributions_;
    std::vector<Versement> versements_;
};

} // namespace uin::bourses
