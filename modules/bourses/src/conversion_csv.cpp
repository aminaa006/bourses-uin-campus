#include "uincampus/bourses/conversion_csv.hpp"

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

#include "uincampus/bourses/criteres.hpp"
#include "uincampus/bourses/csv_bourses.hpp"
#include "uincampus/bourses/statut.hpp"

namespace uin::bourses {
namespace {

std::string joindre(const std::string& dossier, const std::string& fichier) {
    if (dossier.empty()) return fichier;
    if (dossier.back() == '/') return dossier + fichier;
    return dossier + "/" + fichier;
}

int anneeDepuisAcademique(const std::string& anneeAcad) {
    if (anneeAcad.size() < 4) return 0;
    return std::stoi(anneeAcad.substr(0, 4));
}

std::string academiqueDepuisAnnee(int annee) {
    return std::to_string(annee) + "-" + std::to_string(annee + 1);
}

StatutDemande statutDepuisTexte(const std::string& txt) {
    if (txt == "Acceptée" || txt == "Acceptee") return StatutDemande::Acceptee;
    if (txt == "Refusée" || txt == "Refusee") return StatutDemande::Refusee;
    return StatutDemande::EnAttente;
}

} // namespace

bool sauvegarderGestionnaire(const GestionnaireBourses& g, const std::string& dossier) {
    if (!dossier.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(dossier, ec);
        if (ec) return false;
    }

    std::vector<ProgrammeCsv> programmes;
    for (const auto& p : g.programmes()) {
        ProgrammeCsv row;
        row.code = p.code();
        row.nom = p.nom();
        row.montant_unitaire = p.montantUnitaire().valeur();
        row.budget_total = p.budgetTotal().valeur();
        row.annee = anneeDepuisAcademique(p.anneeAcademique());
        row.ouvert = p.estOuvert();
        row.criteres = criteresVersTexte(p.criteres());
        programmes.push_back(std::move(row));
    }

    std::vector<DemandeCsv> demandes;
    for (const auto& d : g.demandes()) {
        DemandeCsv row;
        row.id = d.id();
        row.matricule = d.dossier().matricule;
        row.code_programme = d.codeProgramme();
        row.date = d.dateSoumission();
        row.moyenne = d.dossier().moyenne;
        row.credits = d.dossier().credits;
        row.revenu_familial = d.dossier().revenuFamilial.valeur();
        row.pieces_completes = d.dossier().piecesCompletes;
        row.statut = std::string{libelle(d.statut())};
        demandes.push_back(std::move(row));
    }

    std::vector<EcheanceCsv> echeances;
    for (const auto& e : g.echeances()) {
        EcheanceCsv row;
        row.id_demande = e.idDemande();
        row.mois = std::to_string(e.mois());
        row.montant_prevu = e.montantPrevu().valeur();
        row.payee = e.estPayee();
        echeances.push_back(std::move(row));
    }

    return sauvegarder_programmes_csv(joindre(dossier, "programmes.csv"), programmes)
        && sauvegarder_demandes_csv(joindre(dossier, "demandes.csv"), demandes)
        && sauvegarder_echeances_csv(joindre(dossier, "echeances.csv"), echeances);
}

bool chargerGestionnaire(GestionnaireBourses& g, const std::string& dossier) {
    const ResultatImportCsv res = charger_tout_csv(
        joindre(dossier, "programmes.csv"),
        joindre(dossier, "demandes.csv"),
        joindre(dossier, "echeances.csv"));

    if (!res.ok) return false;

    try {
        GestionnaireBourses nouveau;

        for (const auto& row : res.programmes) {
            Programme p{
                row.code,
                row.nom,
                Montant{row.montant_unitaire},
                Montant{row.budget_total},
                academiqueDepuisAnnee(row.annee)
            };
            for (const auto& critere : creerCriteres(row.criteres)) {
                p.ajouterCritere(critere);
            }
            if (row.ouvert) p.ouvrir();
            nouveau.ajouterProgramme(std::move(p));
        }

        for (const auto& row : res.demandes) {
            Dossier dossierDemande{
                row.matricule,
                row.moyenne,
                row.credits,
                Montant{row.revenu_familial},
                row.pieces_completes
            };
            Demande d{row.id, std::move(dossierDemande), row.code_programme, row.date};
            const StatutDemande st = statutDepuisTexte(row.statut);
            if (st != StatutDemande::EnAttente) {
                d.changerStatut(st);
            }
            const bool retenue = (d.statut() == StatutDemande::Acceptee);
            const std::string id = d.id();
            nouveau.ajouterDemande(std::move(d));
            if (retenue) {
                nouveau.restaurerRetenue(id);
            }
        }

        for (const auto& row : res.echeances) {
            Echeance e{row.id_demande, std::stoi(row.mois), Montant{row.montant_prevu}};
            if (row.payee) e.marquerPayee();
            nouveau.ajouterEcheance(std::move(e));
        }

        g = std::move(nouveau);
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace uin::bourses
