#pragma once

#include <iosfwd>
#include <string>

#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

class Attribution {
  public:
    Attribution(std::string id_etudiant, std::string programme, Montant montant_accorde);

    [[nodiscard]] const std::string& id_etudiant() const { return id_etudiant_; }
    [[nodiscard]] const std::string& programme() const { return programme_; }
    [[nodiscard]] const Montant& montant_accorde() const { return montant_accorde_; }

    friend std::ostream& operator<<(std::ostream& flux, const Attribution& a);

  private:
    std::string id_etudiant_;
    std::string programme_;
    Montant montant_accorde_;
};

} // namespace uin::bourses
