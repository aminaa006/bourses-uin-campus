#pragma once
#include <string>
#include "uincampus/bourses/erreurs.hpp"
#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

/// Mensualité prévue dans l'échéancier d'une demande acceptée.
/// Invariant : idDemande non vide ; mois >= 1 ; montantPrevu > 0.
class Echeance {
public:
    Echeance(std::string idDemande, int mois, Montant montantPrevu);
    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] int mois() const noexcept { return mois_; }
    [[nodiscard]] Montant montantPrevu() const noexcept { return montantPrevu_; }
    [[nodiscard]] bool estPayee() const noexcept { return payee_; }
    void marquerPayee() noexcept { payee_ = true; }
private:
    std::string idDemande_;
    int mois_;
    Montant montantPrevu_;
    bool payee_{false};
};

} // namespace uin::bourses
