#pragma once
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "uincampus/bourses/critere.hpp"
#include "uincampus/bourses/demande.hpp"
#include "uincampus/bourses/dossier.hpp"
#include "uincampus/bourses/echeance.hpp"
#include "uincampus/bourses/erreurs.hpp"
#include "uincampus/bourses/montant.hpp"
#include "uincampus/bourses/resultat_evaluation.hpp"
#include "uincampus/bourses/statut.hpp"
#include "uincampus/bourses/csv_bourses.hpp"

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
    // shared_ptr (et non unique_ptr) car Programme est copié dans vector/optional
    // (ex. retour par valeur de trouverProgramme) : shared_ptr garde la copie légère
    // sans new/delete et sans rendre Programme non copiable.
    std::vector<std::shared_ptr<Critere>> criteres_;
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
    void ajouterEcheance(Echeance echeance);
    void ajouterDemandeRetenue(const std::string& idDemande);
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


// --- Conversions GestionnaireBourses <-> CSV (options 7 et 8) ---
ProgrammeCsv vers_csv(const Programme& programme);
DemandeCsv vers_csv(const Demande& demande);
EcheanceCsv vers_csv(const Echeance& echeance);

bool exporter_gestionnaire_csv(const GestionnaireBourses& gestionnaire,
                               const std::string& chemin_programmes,
                               const std::string& chemin_demandes,
                               const std::string& chemin_echeances,
                               std::string& message);

bool importer_gestionnaire_csv(GestionnaireBourses& gestionnaire,
                               const std::string& chemin_programmes,
                               const std::string& chemin_demandes,
                               const std::string& chemin_echeances,
                               std::string& message);

} // namespace uin::bourses
