// Programme de verification du module Bourses (ET-30, ET-31).
// Chaque cas affiche [OK] ou [ECHEC] ; code de retour 0 si tout passe, 1 sinon.
#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "uincampus/bourses/criteres.hpp"
#include "uincampus/bourses/csv_bourses.hpp"
#include "uincampus/bourses/programme.hpp"

using namespace uin::bourses;

namespace {

int echecs = 0;

void verifier(const std::string& nom, bool reussi)
{
    std::cout << (reussi ? "[OK]    " : "[ECHEC] ") << nom << '\n';
    if (!reussi) {
        ++echecs;
    }
}

// Cas 1 (limite) : une moyenne egale au seuil est acceptee.
void moyenne_egale_au_seuil()
{
    const CritereMoyenne critere{12.0};
    const Dossier dossier{.matricule = "M1", .moyenne = 12.0};
    verifier("moyenne exactement egale au seuil", critere.estSatisfait(dossier));
}

// Cas 2 (limite) : trois demandes a egalite, budget pour deux.
void budget_epuise_sur_egalite()
{
    GestionnaireBourses gestionnaire;
    Programme programme{"SOC", "Bourse sociale", Montant{50000}, Montant{100000}, "2026-2027"};
    programme.ajouterCritere(std::make_shared<CritereMoyenne>(12.0));
    programme.ouvrir();
    gestionnaire.ajouterProgramme(programme);

    // Ordre de depot volontairement melange : le matricule doit departager.
    for (const std::string id : {"3", "1", "2"}) {
        const Dossier dossier{.matricule = "M" + id,
                              .moyenne = 14.0,
                              .credits = 30,
                              .revenuFamilial = Montant{80000},
                              .piecesCompletes = true};
        gestionnaire.ajouterDemande(Demande{"D" + id, dossier, "SOC", "2026-12-01"});
        gestionnaire.evaluerDemande("D" + id);
    }

    const auto retenues = gestionnaire.selectionnerDemandes("SOC");
    verifier("budget epuise au milieu d'une egalite de rang",
             retenues == std::vector<std::string>{"D1", "D2"}
                 && gestionnaire.budgetRestant("SOC") == Montant{0});
}

// Cas 3 (erreur) : un montant negatif est refuse.
void montant_negatif_refuse()
{
    bool refuse = false;
    try {
        const Montant montant{-1};
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier("montant negatif refuse", refuse);
}

// Cas 4 (erreur) : une demande sans matricule est refusee.
void matricule_vide_refuse()
{
    bool refuse = false;
    try {
        const Demande demande{"D1", Dossier{}, "SOC", "2026-12-01"};
    } catch (const ErreurBourses&) {
        refuse = true;
    }
    verifier("demande avec matricule vide refusee", refuse);
}

// Cas 5 (fichier) : sauvegarder, recharger, comparer chaque champ.
void aller_retour_csv()
{
    namespace fs = std::filesystem;
    const fs::path dossier = fs::temp_directory_path() / "verification_bourses";
    fs::create_directories(dossier);
    const auto chemin = [&dossier](const char* nom) { return (dossier / nom).string(); };

    const ProgrammeCsv p{"SOC", "Bourse sociale", 50000, 100000, "2026-2027", true, "moyenne=12"};
    const DemandeCsv d{"D1", "M1", "SOC", "2026-12-01", 12.5, 30, 80000, true, "Acceptee"};
    const EcheanceCsv e{"D1", "1", 50000, false};

    const bool sauve = sauvegarder_programmes_csv(chemin("programmes.csv"), {p})
                       && sauvegarder_demandes_csv(chemin("demandes.csv"), {d})
                       && sauvegarder_echeances_csv(chemin("echeances.csv"), {e});
    const auto r = charger_tout_csv(chemin("programmes.csv"), chemin("demandes.csv"),
                                    chemin("echeances.csv"));

    bool identique = sauve && r.ok && r.programmes.size() == 1 && r.demandes.size() == 1
                     && r.echeances.size() == 1;
    if (identique) {
        const auto& p2 = r.programmes.front();
        const auto& d2 = r.demandes.front();
        const auto& e2 = r.echeances.front();
        identique = p2.code == p.code && p2.nom == p.nom
                    && p2.montant_unitaire == p.montant_unitaire
                    && p2.budget_total == p.budget_total && p2.annee == p.annee
                    && p2.ouvert == p.ouvert && p2.criteres == p.criteres && d2.id == d.id
                    && d2.matricule == d.matricule && d2.code_programme == d.code_programme
                    && d2.date == d.date && d2.moyenne == d.moyenne && d2.credits == d.credits
                    && d2.revenu_familial == d.revenu_familial
                    && d2.pieces_completes == d.pieces_completes && d2.statut == d.statut
                    && e2.id_demande == e.id_demande && e2.mois == e.mois
                    && e2.montant_prevu == e.montant_prevu && e2.payee == e.payee;
    }
    fs::remove_all(dossier);
    verifier("aller-retour CSV", identique);
}

} // namespace

int main()
{
    try {
        moyenne_egale_au_seuil();
        budget_epuise_sur_egalite();
        montant_negatif_refuse();
        matricule_vide_refuse();
        aller_retour_csv();
    } catch (const std::exception& erreur) {
        std::cout << "[ECHEC] exception inattendue : " << erreur.what() << '\n';
        return 1;
    }
    std::cout << echecs << " echec(s) sur 5 cas\n";
    return echecs == 0 ? 0 : 1;
}