#include "uincampus/bourses/csv_bourses.hpp"

#include <charconv>
#include <fstream>
#include <string_view>

namespace uin::bourses {
namespace {

std::vector<std::string> decouper_ligne(std::string_view ligne) {
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.remove_suffix(1);
    }
    std::vector<std::string> champs;
    std::size_t debut = 0;
    while (true) {
        const std::size_t pos = ligne.find(';', debut);
        if (pos == std::string_view::npos) {
            champs.emplace_back(ligne.substr(debut));
            break;
        }
        champs.emplace_back(ligne.substr(debut, pos - debut));
        debut = pos + 1;
    }
    return champs;
}

bool parser_bool(std::string_view s, bool& out) {
    if (s == "1" || s == "true" || s == "TRUE" || s == "oui" || s == "OUI") {
        out = true;
        return true;
    }
    if (s == "0" || s == "false" || s == "FALSE" || s == "non" || s == "NON") {
        out = false;
        return true;
    }
    return false;
}

bool parser_int(std::string_view s, int& out) {
    int val = 0;
    const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), val);
    if (ec != std::errc{} || ptr != s.data() + s.size()) {
        return false;
    }
    out = val;
    return true;
}

bool parser_ll(std::string_view s, long long& out) {
    long long val = 0;
    const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), val);
    if (ec != std::errc{} || ptr != s.data() + s.size()) {
        return false;
    }
    out = val;
    return true;
}

bool parser_double(std::string_view s, double& out) {
    std::string copie(s);
    for (char& c : copie) {
        if (c == ',') {
            c = '.';
        }
    }
    try {
        std::size_t idx = 0;
        const double val = std::stod(copie, &idx);
        if (idx != copie.size()) {
            return false;
        }
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

bool lire_programmes(const std::string& chemin, std::vector<ProgrammeCsv>& out, std::string& err) {
    std::ifstream in(chemin);
    if (!in) {
        err = "Impossible d'ouvrir " + chemin;
        return false;
    }
    std::string ligne;
    std::size_t num_ligne = 0;
    while (std::getline(in, ligne)) {
        ++num_ligne;
        if (num_ligne == 1 || ligne.empty()) {
            continue;
        }
        const auto c = decouper_ligne(ligne);
        if (c.size() != 7) {
            err = chemin + " ligne " + std::to_string(num_ligne) + " : 7 colonnes attendues";
            return false;
        }
        ProgrammeCsv p;
        p.code = c[0];
        p.nom = c[1];
        if (!parser_ll(c[2], p.montant_unitaire) || !parser_ll(c[3], p.budget_total) ||
            !parser_int(c[4], p.annee) || !parser_bool(c[5], p.ouvert)) {
            err = chemin + " ligne " + std::to_string(num_ligne) + " : type invalide";
            return false;
        }
        p.criteres = c[6];
        out.push_back(std::move(p));
    }
    return true;
}

bool lire_demandes(const std::string& chemin, std::vector<DemandeCsv>& out, std::string& err) {
    std::ifstream in(chemin);
    if (!in) {
        err = "Impossible d'ouvrir " + chemin;
        return false;
    }
    std::string ligne;
    std::size_t num_ligne = 0;
    while (std::getline(in, ligne)) {
        ++num_ligne;
        if (num_ligne == 1 || ligne.empty()) {
            continue;
        }
        const auto c = decouper_ligne(ligne);
        if (c.size() != 9) {
            err = chemin + " ligne " + std::to_string(num_ligne) + " : 9 colonnes attendues";
            return false;
        }
        DemandeCsv d;
        d.id = c[0];
        d.matricule = c[1];
        d.code_programme = c[2];
        d.date = c[3];
        if (!parser_double(c[4], d.moyenne) || !parser_int(c[5], d.credits) ||
            !parser_ll(c[6], d.revenu_familial) || !parser_bool(c[7], d.pieces_completes)) {
            err = chemin + " ligne " + std::to_string(num_ligne) + " : type invalide";
            return false;
        }
        d.statut = c[8];
        out.push_back(std::move(d));
    }
    return true;
}

bool lire_echeances(const std::string& chemin, std::vector<EcheanceCsv>& out, std::string& err) {
    std::ifstream in(chemin);
    if (!in) {
        err = "Impossible d'ouvrir " + chemin;
        return false;
    }
    std::string ligne;
    std::size_t num_ligne = 0;
    while (std::getline(in, ligne)) {
        ++num_ligne;
        if (num_ligne == 1 || ligne.empty()) {
            continue;
        }
        const auto c = decouper_ligne(ligne);
        if (c.size() != 4) {
            err = chemin + " ligne " + std::to_string(num_ligne) + " : 4 colonnes attendues";
            return false;
        }
        EcheanceCsv e;
        e.id_demande = c[0];
        e.mois = c[1];
        if (!parser_ll(c[2], e.montant_prevu) || !parser_bool(c[3], e.payee)) {
            err = chemin + " ligne " + std::to_string(num_ligne) + " : type invalide";
            return false;
        }
        out.push_back(std::move(e));
    }
    return true;
}

} // namespace

bool sauvegarder_programmes_csv(const std::string& chemin, const std::vector<ProgrammeCsv>& items) {
    std::ofstream out(chemin);
    if (!out) {
        return false;
    }
    out << "code;nom;montant_unitaire;budget_total;annee;ouvert;criteres\n";
    for (const auto& p : items) {
        out << p.code << ';' << p.nom << ';' << p.montant_unitaire << ';' << p.budget_total << ';'
            << p.annee << ';' << (p.ouvert ? 1 : 0) << ';' << p.criteres << '\n';
    }
    return static_cast<bool>(out);
}

bool sauvegarder_demandes_csv(const std::string& chemin, const std::vector<DemandeCsv>& items) {
    std::ofstream out(chemin);
    if (!out) {
        return false;
    }
    out << "id;matricule;code_programme;date;moyenne;credits;revenu_familial;pieces_completes;statut\n";
    for (const auto& d : items) {
        out << d.id << ';' << d.matricule << ';' << d.code_programme << ';' << d.date << ';'
            << d.moyenne << ';' << d.credits << ';' << d.revenu_familial << ';'
            << (d.pieces_completes ? 1 : 0) << ';' << d.statut << '\n';
    }
    return static_cast<bool>(out);
}

bool sauvegarder_echeances_csv(const std::string& chemin, const std::vector<EcheanceCsv>& items) {
    std::ofstream out(chemin);
    if (!out) {
        return false;
    }
    out << "id_demande;mois;montant_prevu;payee\n";
    for (const auto& e : items) {
        out << e.id_demande << ';' << e.mois << ';' << e.montant_prevu << ';'
            << (e.payee ? 1 : 0) << '\n';
    }
    return static_cast<bool>(out);
}

ResultatImportCsv charger_tout_csv(const std::string& chemin_programmes,
                                  const std::string& chemin_demandes,
                                  const std::string& chemin_echeances) {
    ResultatImportCsv res;
    std::vector<ProgrammeCsv> p;
    std::vector<DemandeCsv> d;
    std::vector<EcheanceCsv> e;
    std::string err;

    if (!lire_programmes(chemin_programmes, p, err) ||
        !lire_demandes(chemin_demandes, d, err) ||
        !lire_echeances(chemin_echeances, e, err)) {
        res.ok = false;
        res.message = err;
        return res;
    }

    res.ok = true;
    res.message = "Import CSV OK";
    res.programmes = std::move(p);
    res.demandes = std::move(d);
    res.echeances = std::move(e);
    return res;
}

} // namespace uin::bourses
