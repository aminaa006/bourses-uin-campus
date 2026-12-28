#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <filesystem>
#include "uincampus/bourses/csv_bourses.hpp"
#include "uincampus/bourses/criteres.hpp"
#include "uincampus/bourses/menu_bourses.hpp"
#include "uincampus/bourses/programme.hpp"

namespace {

bool date_valide(const std::string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < d.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (d[i] < '0' || d[i] > '9') return false;
    }
    return true;
}

std::string lire(const std::string& invite) {
    std::cout << invite;
    std::string ligne;
    std::getline(std::cin, ligne);
    return ligne;
}

}  // namespace

int main() {
    using namespace uin::bourses;

    GestionnaireBourses gestionnaire;
    ActionsMenuBourses actions;

    actions.definir_programme = [&]() {
        const std::string code = lire("Code programme : ");
        const std::string nom = lire("Nom programme : ");
        const long long montant = std::stoll(lire("Montant unitaire : "));
        const long long budget = std::stoll(lire("Budget total : "));
        const std::string annee = lire("Annee academique (ex. 2026-2027) : ");
        const std::string criteres_txt =
            lire("Criteres (ex. moyenne=12|credits=30|revenu=80000|pieces) : ");

        Programme p{code, nom, Montant{montant}, Montant{budget}, annee};
        for (const auto& c : creerCriteres(criteres_txt)) {
            p.ajouterCritere(c);
        }
        p.ouvrir();
        gestionnaire.ajouterProgramme(p);
        std::cout << "Programme ajoute et ouvert.\n";
        return true;
    };

    actions.deposer_demande = [&]() {
        const std::string id = lire("ID demande : ");
        const std::string matricule = lire("Matricule : ");
        const std::string code = lire("Code programme : ");
        const std::string date = lire("Date (AAAA-MM-JJ) : ");
        if (!date_valide(date)) {
            std::cout << "Format de date invalide (attendu AAAA-MM-JJ).\n";
            return true;
        }
        const double moyenne = std::stod(lire("Moyenne : "));
        const int credits = std::stoi(lire("Credits : "));
        const long long revenu = std::stoll(lire("Revenu : "));
        const std::string pieces_txt = lire("Pieces completes (o/n) : ");
        const bool pieces =
            (!pieces_txt.empty() && (pieces_txt[0] == 'o' || pieces_txt[0] == 'O'));

        Dossier d{matricule, moyenne, credits, Montant{revenu}, pieces};
        gestionnaire.ajouterDemande(Demande{id, d, code, date});
        std::cout << "Demande enregistree.\n";
        return true;
    };

    actions.evaluer_demandes = [&]() {
        const std::string id = lire("ID demande : ");
        const auto r = gestionnaire.evaluerDemande(id);
        std::cout << "Eligible : " << (r.eligible() ? "oui" : "non") << "\n";
        for (const auto& msg : r.criteresNonSatisfaits()) {
            std::cout << "  - " << msg << "\n";
        }
        return true;
    };

    actions.classer_et_retenir = [&]() {
        const std::string code = lire("Code programme : ");
        const auto retenues = gestionnaire.selectionnerDemandes(code);
        std::cout << "Demandes retenues :\n";
        for (const auto& id : retenues) {
            std::cout << "  - " << id << "\n";
        }
        return true;
    };

    actions.generer_echeancier = [&]() {
        const std::string id = lire("ID demande : ");
        const int mois = std::stoi(lire("Nombre de mois : "));
        for (const auto& e : gestionnaire.genererEcheancier(id, mois)) {
            std::cout << "  Mois " << e.mois() << " : " << e.montantPrevu() << "\n";
        }
        return true;
    };

    actions.afficher_rapport = [&]() {
        std::cout << "=== Programmes ===\n";
        for (const auto& p : gestionnaire.programmes()) {
            std::cout << p.code() << " | " << p.nom()
                      << " | Budget restant : " << gestionnaire.budgetRestant(p.code())
                      << "\n";
        }
        std::cout << "=== Demandes ===\n";
        for (const auto& d : gestionnaire.demandes()) {
            std::cout << d.id() << " | " << d.dossier().matricule
                      << " | " << libelle(d.statut()) << "\n";
        }
        return true;
    };

    actions.sauvegarder_csv = [&]() {
        namespace fs = std::filesystem;
        const fs::path dir{"donnees"};
        std::error_code ec;
        fs::create_directories(dir, ec);

        std::vector<ProgrammeCsv> progs;
        for (const auto& p : gestionnaire.programmes()) {
            ProgrammeCsv row;
            row.code = p.code();
            row.nom = p.nom();
            row.montant_unitaire = p.montantUnitaire().valeur();
            row.budget_total = p.budgetTotal().valeur();
            row.annee = p.anneeAcademique();
            row.ouvert = p.estOuvert();
            row.criteres = "";
            progs.push_back(row);
        }

        std::vector<DemandeCsv> dems;
        for (const auto& d : gestionnaire.demandes()) {
            DemandeCsv row;
            row.id = d.id();
            row.matricule = d.dossier().matricule;
            row.code_programme = d.codeProgramme();
            row.date = d.dateSoumission();
            row.moyenne = d.dossier().moyenne;
            row.credits = d.dossier().credits;
            row.revenu_familial = d.dossier().revenuFamilial.valeur();
            row.pieces_completes = d.dossier().piecesCompletes;
            row.statut = libelle(d.statut());
            dems.push_back(row);
        }

        std::vector<EcheanceCsv> echs;

        const bool ok =
            sauvegarder_programmes_csv((dir / "programmes.csv").string(), progs) &&
            sauvegarder_demandes_csv((dir / "demandes.csv").string(), dems) &&
            sauvegarder_echeances_csv((dir / "echeances.csv").string(), echs);

        std::cout << (ok ? "Sauvegarde reussie.\n" : "Echec de la sauvegarde.\n");
        return ok;
    };

    actions.charger_csv = [&]() {
        const auto res = charger_tout_csv(
            "donnees/programmes.csv",
            "donnees/demandes.csv",
            "donnees/echeances.csv");
        std::cout << res.message << "\n";
        return res.ok;
    };

    return static_cast<int>(executer_menu_bourses(std::cin, std::cout, actions));
}
