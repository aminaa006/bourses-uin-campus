#pragma once

#include <string>

#include "uincampus/bourses/montant.hpp"

namespace uin::bourses {

/// Données d'une demande, utilisées pour évaluer les critères.
/// Agrégat : simple regroupement de données, sans invariant propre
/// (les critères et la demande vérifient les valeurs).
struct Dossier {
    std::string matricule;
    double moyenne{};
    int credits{};
    Montant revenuFamilial{};
    bool piecesCompletes{};
};

} // namespace uin::bourses
