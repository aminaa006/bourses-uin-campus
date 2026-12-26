#pragma once
#include <optional>
#include <string>
#include <vector>
#include "uincampus/bourses/erreurs.hpp"

namespace uin::bourses {

/// Résultat d'évaluation d'une demande.
/// Invariant : si eligible == false, criteresNonSatisfaits n'est pas vide.
class ResultatEvaluation {
public:
    ResultatEvaluation(std::string idDemande, bool eligible, int score,
                       std::vector<std::string> criteresNonSatisfaits = {});
    [[nodiscard]] const std::string& idDemande() const noexcept { return idDemande_; }
    [[nodiscard]] bool eligible() const noexcept { return eligible_; }
    [[nodiscard]] int score() const noexcept { return score_; }
    [[nodiscard]] const std::vector<std::string>& criteresNonSatisfaits() const noexcept {
        return criteresNonSatisfaits_;
    }
    [[nodiscard]] std::optional<std::string> motif() const;
private:
    std::string idDemande_;
    bool eligible_;
    int score_;
    std::vector<std::string> criteresNonSatisfaits_;
};

} // namespace uin::bourses
