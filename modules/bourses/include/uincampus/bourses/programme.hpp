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

/// Programme de bourse.
/// Invariant : code, nom, annee non vides ; montantUnitaire > 0 ; budgetTotal >= montantUnitaire.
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
    [[nodiscard]] const std::vector<std::shared_ptr<Critere>>& criteres() const noexcept { return criteres_; }
private:
    std::string code_, nom_, anneeAcademique_;
    Montant montantUnitaire_, budgetTotal_;
    bool ouvert_{false};
    std::vector<std::shared_ptr<Critere>> criteres_;
};

/// Demande de bourse (etudiant reference par matricule).
/// Invariant : id, codeProgramme, date, matricule non vides ; statut final non modifiable.
class Demande {
public:
    Demande(std::string id, Dossier dossier, std::string codeProgramme, std::string dateSoumission);
    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const Dossier& dossier() const noexcept { return dossier_; }
    [[nodiscard]] const std::string& codeProgramme() const noexcept { return codeProgramme_; }
    [[nodiscard]] const std::string& dateSoumission() const noexcept { return dateSoumission_; }
    [[nodiscard]] StatutDemande statut() const noexcept { return statut_; }
    void changerStatut(StatutDemande nouveau);
private:
    std::string id_, codeProgramme_, dateSoumission_;
    Dossier dossier_;
    StatutDemande statut_{StatutDemande::EnAttente};
};

/// Resultat d'evaluation d'une demande.
/// Invariant : si eligible == false, criteresNonSatisfaits n'est pas vide.
class ResultatEvaluation {
public:
    ResultatEvaluation(std::string idDemande, bool eligible, int score,
                       std::vector<std::string> criteresNonSatisfaits = {});
    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] bool eligible() const noexcept { return eligible_; }
    [[nodiscard]] int score() const noexcept { return score_; }
    [[nodiscard]] const std::vector<std::string>& criteresNonSatisfaits() const noexcept { return criteresNonSatisfaits_; }
    [[nodiscard]] std::optional<std::string> motif() const;
private:
    std::string idDemande_;
    bool eligible_;
    int score_;
    std::vector<std::string> criteresNonSatisfaits_;
};

/// Mensualite prevue dans l'echeancier d'une demande acceptee.
/// Invariant : idDemande non vide ; mois >= 1 ; montantPrevu > 0.
class Echeance {
public:
    Echeance(std::string idDemande, int mois, Montant montantPrevu);
    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] int mois() const noexcept { return mois_; }
    [[nodiscard]] Montant montantPrevu() const noexcept { return montantPrevu_; }
    [[nodiscard]] bool estPayee() const noexcept { return payee_; }
    void marquerPayee() noexcept { payee_ = true; }
private:
    std::string idDemande_;
    int mois_;
    Montant montantPrevu_;
    bool payee_{false};
};

/// Service central : evaluation, classement, budget, egalites, echeancier.
/// Invariant : pas de doublon code/id ; total attribue <= budget total.
class GestionnaireBourses {
public:
    void ajouterProgramme(Programme programme);
    void ajouterDemande(Demande demande);
    [[nodiscard]] std::optional<Programme> trouverProgramme(const std::string& code) const;
    [[nodiscard]] std::optional<Demande> trouverDemande(const std::string& id) const;
    ResultatEvaluation evaluerDemande(const std::string& idDemande);
    [[nodiscard]] std::vector<std::string> classerDemandes(const std::string& codeProgramme) const;
    std::vector<std::string> selectionnerDemandes(const std::string& codeProgramme);
    std::vector<Echeance> genererEcheancier(const std::string& idDemande, int nombreMensualites);
    [[nodiscard]] Montant budgetRestant(const std::string& codeProgramme) const;
    [[nodiscard]] const std::vector<Programme>& programmes() const noexcept { return programmes_; }
    [[nodiscard]] const std::vector<Demande>& demandes() const noexcept { return demandes_; }
    [[nodiscard]] const std::vector<ResultatEvaluation>& evaluations() const noexcept { return evaluations_; }
    [[nodiscard]] const std::vector<std::string>& demandesRetenues() const noexcept { return demandesRetenues_; }
    [[nodiscard]] const std::vector<Echeance>& echeances() const noexcept { return echeances_; }
private:
    std::vector<Programme> programmes_;
    std::vector<Demande> demandes_;
    std::vector<ResultatEvaluation> evaluations_;
    std::vector<std::string> demandesRetenues_;
    std::vector<Echeance> echeances_;
};

} // namespace uin::bourses
