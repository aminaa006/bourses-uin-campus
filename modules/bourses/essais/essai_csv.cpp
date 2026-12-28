#include "uincampus/bourses/csv_bourses.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

int main() {
    const fs::path dir = fs::temp_directory_path() / "essai_bourses_csv";
    fs::create_directories(dir);

    const std::string p_prog = (dir / "programmes.csv").string();
    const std::string p_dem = (dir / "demandes.csv").string();
    const std::string p_ech = (dir / "echeances.csv").string();

    const std::vector<uin::bourses::ProgrammeCsv> progs = {
        {"EXC", "Excellence", 50000, 1000000, "2026-2027", true, "moyenne>=14"}
    };
    const std::vector<uin::bourses::DemandeCsv> dems = {
        {"D1", "UIN2026001", "EXC", "2026-10-01", 15.5, 60, 120000, true, "Acceptee"}
    };
    const std::vector<uin::bourses::EcheanceCsv> echs = {
        {"D1", "2026-11", 50000, false}
    };

    const bool ok_save = uin::bourses::sauvegarder_programmes_csv(p_prog, progs) &&
                         uin::bourses::sauvegarder_demandes_csv(p_dem, dems) &&
                         uin::bourses::sauvegarder_echeances_csv(p_ech, echs);

    const auto ok_roundtrip = uin::bourses::charger_tout_csv(p_prog, p_dem, p_ech);
    std::cout << "[CAS 1 aller-retour] "
              << (ok_save && ok_roundtrip.ok && ok_roundtrip.echeances.size() == 1 ? "PASS" : "FAIL")
              << " - " << ok_roundtrip.message << '\n';

    const auto err_absent = uin::bourses::charger_tout_csv((dir / "manquant.csv").string(), p_dem, p_ech);
    std::cout << "[CAS 2 fichier absent] " << (!err_absent.ok ? "PASS" : "FAIL")
              << " - " << err_absent.message << '\n';

    const std::string p_bad = (dir / "echeances_bad.csv").string();
    {
        std::ofstream bad(p_bad);
        bad << "id_demande;mois;montant_prevu;payee\n";
        bad << "D1;2026-11;PAS_UN_NOMBRE;0\n";
    }
    const auto err_bad = uin::bourses::charger_tout_csv(p_prog, p_dem, p_bad);
    std::cout << "[CAS 3 ligne invalide] "
              << (!err_bad.ok && err_bad.programmes.empty() ? "PASS" : "FAIL")
              << " - " << err_bad.message << '\n';

    fs::remove_all(dir);
    return (ok_save && ok_roundtrip.ok && !err_absent.ok && !err_bad.ok) ? 0 : 1;
}
