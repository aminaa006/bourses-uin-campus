#pragma once

#include <string>
#include <vector>

namespace uin::bourses {

struct ProgrammeCsv {
    std::string code;
    std::string nom;
    long long montant_unitaire = 0;
    long long budget_total = 0;
    int annee = 0;
    bool ouvert = false;
    std::string criteres;
};

struct DemandeCsv {
    std::string id;
    std::string matricule;
    std::string code_programme;
    std::string date;
    double moyenne = 0.0;
    int credits = 0;
    long long revenu_familial = 0;
    bool pieces_completes = false;
    std::string statut;
};

struct EcheanceCsv {
    std::string id_demande;
    std::string mois;
    long long montant_prevu = 0;
    bool payee = false;
};

struct ResultatImportCsv {
    bool ok = false;
    std::string message;
    std::vector<ProgrammeCsv> programmes;
    std::vector<DemandeCsv> demandes;
    std::vector<EcheanceCsv> echeances;
};

bool sauvegarder_programmes_csv(const std::string& chemin, const std::vector<ProgrammeCsv>& items);
bool sauvegarder_demandes_csv(const std::string& chemin, const std::vector<DemandeCsv>& items);
bool sauvegarder_echeances_csv(const std::string& chemin, const std::vector<EcheanceCsv>& items);

ResultatImportCsv charger_tout_csv(const std::string& chemin_programmes,
                                  const std::string& chemin_demandes,
                                  const std::string& chemin_echeances);

} // namespace uin::bourses
