#pragma once

#include <string_view>

namespace uin::bourses {

/// État d'une demande d'aide.
/// Invariant : une demande est toujours dans l'un de ces trois états.
enum class StatutDemande { EnAttente, Acceptee, Refusee };

/// Texte lisible d'un statut, pour les messages et le rapport.
[[nodiscard]] constexpr std::string_view libelle(StatutDemande s)
{
    switch (s) {
    case StatutDemande::EnAttente: return "En attente";
    case StatutDemande::Acceptee: return "Acceptée";
    case StatutDemande::Refusee: return "Refusée";
    }
    return "?";
}

} // namespace uin::bourses
