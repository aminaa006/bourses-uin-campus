#pragma once

#include <iosfwd>
#include <string>

#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

class Versement {
  public:
    Versement(std::string id_etudiant, Montant montant, std::string date);

    [[nodiscard]] const std::string& id_etudiant() const { return id_etudiant_; }
    [[nodiscard]] const Montant& montant() const { return montant_; }
    [[nodiscard]] const std::string& date() const { return date_; }
    [[nodiscard]] bool est_effectue() const { return effectue_; }

    void marquer_effectue();

    friend std::ostream& operator<<(std::ostream& flux, const Versement& v);

  private:
    std::string id_etudiant_;
    Montant montant_;
    std::string date_;
    bool effectue_{false};
};

} // namespace uin::bourses
