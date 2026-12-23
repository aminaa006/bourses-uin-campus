#pragma once

#include <iosfwd>
#include <string>

#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

class Versement {
  public:
    Versement(std::string idEtudiant, Montant montant, std::string date);

    [[nodiscard]] const std::string& idEtudiant() const { return idEtudiant_; }
    [[nodiscard]] const Montant& montant() const { return montant_; }
    [[nodiscard]] const std::string& date() const { return date_; }
    [[nodiscard]] bool estEffectue() const { return effectue_; }

    void marquerEffectue();

    friend std::ostream& operator<<(std::ostream& flux, const Versement& v);

  private:
    std::string idEtudiant_;
    Montant montant_;
    std::string date_;
    bool effectue_{false};
};

} // namespace uin::bourses
