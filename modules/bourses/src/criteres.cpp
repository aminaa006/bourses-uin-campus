#include "uincampus/bourses/criteres.hpp"

#include <format>

#include "uincampus/bourses/dossier.hpp"
#include "uincampus/bourses/erreurs.hpp"

namespace uin::bourses {

CritereMoyenne::CritereMoyenne(double seuil) : seuil_{seuil}
{
    if (seuil_ < 0.0 || seuil_ > 20.0) {
        throw ErreurBourses("CritereMoyenne : le seuil doit être entre 0 et 20");
    }
}

bool CritereMoyenne::estSatisfait(const Dossier& dossier) const
{
    return dossier.moyenne >= seuil_;
}

std::string CritereMoyenne::description() const
{
    return std::format("moyenne >= {}", seuil_);
}

CritereCredits::CritereCredits(int minimum) : minimum_{minimum}
{
    if (minimum_ < 0) {
        throw ErreurBourses("CritereCredits : le minimum ne peut pas être négatif");
    }
}

bool CritereCredits::estSatisfait(const Dossier& dossier) const
{
    return dossier.credits >= minimum_;
}

std::string CritereCredits::description() const
{
    return std::format("crédits >= {}", minimum_);
}

CritereSocial::CritereSocial(Montant revenuMax) : revenuMax_{revenuMax} {}

bool CritereSocial::estSatisfait(const Dossier& dossier) const
{
    // Revenu familial inférieur ou égal au plafond.
    // Montant a seulement les opérateurs < et == : on combine les deux.
    return dossier.revenuFamilial < revenuMax_ || dossier.revenuFamilial == revenuMax_;
}

std::string CritereSocial::description() const
{
    return std::format("revenu familial <= {} FCFA", revenuMax_.valeur());
}

bool CritereAdministratif::estSatisfait(const Dossier& dossier) const
{
    return dossier.piecesCompletes;
}

std::string CritereAdministratif::description() const
{
    return "pièces complètes";
}

} // namespace uin::bourses