#pragma once

#include <string>
#include <vector>

namespace uin::bourses {

/// @file csv_bourses.hpp
/// @brief Persistance CSV du module bourses (separateur ';', standard C++23).
///
/// Format des colonnes et alignement avec les classes de Yassine :
/// - programmes.csv : code;nom;montant_unit;budget_total;annee;ouvert;criteres
///   * annee : format texte attendu par Yassine ("2026-2027"). Si un entier
///     (ex. "2026") est present dans un ancien fichier, la couche metier/menu
///     le signale ou le normalise.
///   * criteres : format convenu "moyenne=14|credits=30|pieces". La conversion
///     texte <-> objets Critere lors du rechargement est assuree par la couche
///     metier / le parseur du module bourses (et non par le stockage brut
///     CSV) afin de ne pas perdre les criteres.
/// - demandes.csv : id;matricule;code_programme;date;moyenne;credits;revenu_familial;pieces_completes;statut
/// - echeances.csv : id_demande;mois;montant_prevu;payee
///   * mois : numero de mensualite attendu (1, 2, 3...) aligne sur Yassine.
///     Les anciennes valeurs "AAAA-MM" (ex. "2026-11") ne sont plus la norme
///     et doivent etre converties/rejetees par la couche d'import ou le menu.

/// @brief Representation brute d'une ligne de programmes.csv.
/// Invariant : aucune validation metier ici ; les champs restent bruts et la
/// conversion/verification vers Programme est assuree par le menu ou la couche
/// metier (montants et budgets >= 0 en unite entiere).
struct ProgrammeCsv {
    std::string code;
    std::string nom;
    long long montant_unitaire = 0;
    long long budget_total = 0;
    std::string annee;
    bool ouvert = false;
    std::string criteres;
};

/// @brief Representation brute d'une ligne de demandes.csv.
/// Invariant : aucune allocation dynamique ni regle d'eligibilite ici ;
/// moyenne, credits et revenu_familial sont stockes tels que lus avant
/// controle par la couche metier.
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

/// @brief Representation brute d'une ligne de echeances.csv.
/// Invariant : mois represente le numero de mensualite (1, 2, 3...) aligne
/// sur Yassine ; montant_prevu >= 0 et l'etat de paiement est porte par payee.
struct EcheanceCsv {
    std::string id_demande;
    std::string mois;
    long long montant_prevu = 0;
    bool payee = false;
};

/// @brief Resultat global d'un import CSV (etat, message et lignes chargees).
/// Invariant : si ok est faux, message explique l'echec ; les vecteurs
/// programmes, demandes et echeances contiennent uniquement les lignes
/// analysees sans rupture de format.
struct ResultatImportCsv {
    bool ok = false;
    std::string message;
    std::vector<ProgrammeCsv> programmes;
    std::vector<DemandeCsv> demandes;
    std::vector<EcheanceCsv> echeances;
};

/// @brief Sauvegarde les programmes dans un fichier CSV (separateur ';').
/// Invariant : n'ecrit pas de pointeurs nus ni d'allocation dynamique ;
/// retourne false si l'ouverture ou l'ecriture du fichier echoue.
bool sauvegarder_programmes_csv(const std::string& chemin, const std::vector<ProgrammeCsv>& items);

/// @brief Sauvegarde les demandes dans un fichier CSV (separateur ';').
/// Invariant : preserve l'ordre des enregistrements ; retourne false si le
/// flux de sortie n'est pas utilisable.
bool sauvegarder_demandes_csv(const std::string& chemin, const std::vector<DemandeCsv>& items);

/// @brief Sauvegarde les echeances dans un fichier CSV (separateur ';').
/// Invariant : ecrit mois comme numero de mensualite (1, 2, 3...) ; retourne
/// false en cas d'erreur d'E/S.
bool sauvegarder_echeances_csv(const std::string& chemin, const std::vector<EcheanceCsv>& items);

/// @brief Charge programmes, demandes et echeances depuis leurs CSV respectifs.
/// Invariant : ne leve pas d'exception non geree sur fichier absent ; renseigne
/// ResultatImportCsv::ok et message pour chaque cas.
ResultatImportCsv charger_tout_csv(const std::string& chemin_programmes,
                                   const std::string& chemin_demandes,
                                   const std::string& chemin_echeances);

} // namespace uin::bourses
