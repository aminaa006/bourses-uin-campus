#include "uincampus/bourses/criteres.hpp"

#include <cstddef>
#include <exception>
#include <format>
#include <memory>
#include <utility>
#include <vector>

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

std::string CritereMoyenne::versTexte() const
{
    return std::format("moyenne={}", seuil_);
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

std::string CritereCredits::versTexte() const
{
    return std::format("credits={}", minimum_);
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

std::string CritereSocial::versTexte() const
{
    return std::format("revenu={}", revenuMax_.valeur());
}

bool CritereAdministratif::estSatisfait(const Dossier& dossier) const
{
    return dossier.piecesCompletes;
}

std::string CritereAdministratif::description() const
{
    return "pièces complètes";
}

std::string CritereAdministratif::versTexte() const
{
    return "pieces";
}

namespace {

// Sépare « nom=valeur » en deux morceaux (valeur vide s'il n'y a pas de « = »).
std::pair<std::string, std::string> separerNomValeur(const std::string& texte)
{
    const auto pos = texte.find('=');
    if (pos == std::string::npos) {
        return {texte, ""};
    }
    return {texte.substr(0, pos), texte.substr(pos + 1)};
}

} // namespace

std::shared_ptr<Critere> creerCritere(const std::string& texte)
{
    const auto [nom, valeur] = separerNomValeur(texte);
    try {
        if (nom == "moyenne") {
            return std::make_shared<CritereMoyenne>(std::stod(valeur));
        }
        if (nom == "credits") {
            return std::make_shared<CritereCredits>(std::stoi(valeur));
        }
        if (nom == "revenu") {
            return std::make_shared<CritereSocial>(Montant{std::stoll(valeur)});
        }
        if (nom == "pieces") {
            return std::make_shared<CritereAdministratif>();
        }
    } catch (const ErreurBourses&) {
        throw;
    } catch (const std::exception&) {
        throw ErreurBourses("Critère illisible : " + texte);
    }
    throw ErreurBourses("Critère inconnu : " + texte);
}

std::vector<std::shared_ptr<Critere>> creerCriteres(const std::string& texte)
{
    std::vector<std::shared_ptr<Critere>> criteres;
    std::size_t debut = 0;
    while (debut <= texte.size()) {
        const auto fin = texte.find('|', debut);
        const auto longueur = (fin == std::string::npos) ? std::string::npos : fin - debut;
        const auto morceau = texte.substr(debut, longueur);
        if (!morceau.empty()) {
            criteres.push_back(creerCritere(morceau));
        }
        if (fin == std::string::npos) {
            break;
        }
        debut = fin + 1;
    }
    return criteres;
}

std::string criteresVersTexte(const std::vector<std::shared_ptr<Critere>>& criteres)
{
    std::string texte;
    for (const auto& critere : criteres) {
        if (!texte.empty()) {
            texte += '|';
        }
        texte += critere->versTexte();
    }
    return texte;
}

} // namespace uin::bourses