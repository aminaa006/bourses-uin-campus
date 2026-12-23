#pragma once

#include <iosfwd>
#include <string>

#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

class Attribution {
  public:
    Attribution(std::string idEtudiant, std::string programme, Montant montantAccorde);

    [[nodiscard]] const std::string& idEtudiant() const { return idEtudiant_; }
    [[nodiscard]] const std::string& programme() const { return programme_; }
    [[nodiscard]] const Montant& montantAccorde() const { return montantAccorde_; }

    friend std::ostream& operator<<(std::ostream& flux, const Attribution& a);

  private:
    std::string idEtudiant_;
    std::string programme_;
    Montant montantAccorde_;
};

} // namespace uin::bourses
