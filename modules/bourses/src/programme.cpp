#include "uincampus/bourses/programme.hpp"
#include "uincampus/bourses/criteres.hpp"
#include <algorithm>
#include <utility>

namespace uin::bourses {

Programme::Programme(std::string code, std::string nom, Montant montantUnitaire,
                     Montant budgetTotal, std::string anneeAcademique)
    : code_{std::move(code)}, nom_{std::move(nom)},
      anneeAcademique_{std::move(anneeAcademique)},
      montantUnitaire_{montantUnitaire}, budgetTotal_{budgetTotal} {
    if (code_.empty() || nom_.empty() || anneeAcademique_.empty())
        throw ErreurBourses("Programme : code, nom et année obligatoires");
    if (montantUnitaire_.valeur() <= 0)
        throw ErreurBourses("Programme : le montant unitaire doit être > 0");
    if (budgetTotal_ < montantUnitaire_)
        throw ErreurBourses("Programme : le budget total doit être >= au montant unitaire");
}

void Programme::ajouterCritere(std::shared_ptr<Critere> critere) {
    if (!critere) throw ErreurBourses("Programme : critère nul interdit");
    criteres_.push_back(std::move(critere));
}

Demande::Demande(std::string id, Dossier dossier, std::string codeProgramme,
                 std::string dateSoumission)
    : id_{std::move(id)}, codeProgramme_{std::move(codeProgramme)},
      dateSoumission_{std::move(dateSoumission)}, dossier_{std::move(dossier)} {
    if (id_.empty() || codeProgramme_.empty() || dateSoumission_.empty()
        || dossier_.matricule.empty())
        throw ErreurBourses("Demande : champs obligatoires manquants");
}

void Demande::changerStatut(StatutDemande nouveau) {
    if (statut_ != StatutDemande::EnAttente && nouveau != statut_) {
        throw ErreurBourses("Demande : statut déjà figé, changement refusé");
    }
    statut_ = nouveau;
}

ResultatEvaluation::ResultatEvaluation(std::string idDemande, bool eligible, int score,
                                       std::vector<std::string> criteresNonSatisfaits)
    : idDemande_{std::move(idDemande)}, eligible_{eligible}, score_{score},
      criteresNonSatisfaits_{std::move(criteresNonSatisfaits)} {
    if (idDemande_.empty())
        throw ErreurBourses("ResultatEvaluation : idDemande vide");
    if (!eligible_ && criteresNonSatisfaits_.empty())
        throw ErreurBourses("ResultatEvaluation : critères non satisfaits requis en cas de refus");
}

std::optional<std::string> ResultatEvaluation::motif() const {
    if (criteresNonSatisfaits_.empty()) return std::nullopt;
    std::string res;
    for (const auto& c : criteresNonSatisfaits_) {
        if (!res.empty()) res += " ; ";
        res += c;
    }
    return res;
}

Echeance::Echeance(std::string idDemande, int mois, Montant montantPrevu)
    : idDemande_{std::move(idDemande)}, mois_{mois}, montantPrevu_{montantPrevu} {
    if (idDemande_.empty() || mois_ < 1 || montantPrevu_.valeur() <= 0)
        throw ErreurBourses("Echeance : paramètres invalides");
}

void GestionnaireBourses::ajouterEcheance(Echeance echeance) {
    echeances_.push_back(std::move(echeance));
}

void GestionnaireBourses::ajouterProgramme(Programme programme) {
    for (const auto& p : programmes_)
        if (p.code() == programme.code())
            throw ErreurBourses("Code programme déjà existant : " + programme.code());
    programmes_.push_back(std::move(programme));
}

void GestionnaireBourses::ajouterDemande(Demande demande) {
    for (const auto& d : demandes_)
        if (d.id() == demande.id())
            throw ErreurBourses("Id demande déjà existant : " + demande.id());
    if (!trouverProgramme(demande.codeProgramme()).has_value())
        throw ErreurBourses("Programme inconnu : " + demande.codeProgramme());
    demandes_.push_back(std::move(demande));
}

std::optional<Programme> GestionnaireBourses::trouverProgramme(const std::string& code) const {
    auto it = std::find_if(programmes_.begin(), programmes_.end(),
                           [&code](const Programme& p) { return p.code() == code; });
    return (it == programmes_.end()) ? std::nullopt : std::optional<Programme>{*it};
}

std::optional<Demande> GestionnaireBourses::trouverDemande(const std::string& id) const {
    auto it = std::find_if(demandes_.begin(), demandes_.end(),
                           [&id](const Demande& d) { return d.id() == id; });
    return (it == demandes_.end()) ? std::nullopt : std::optional<Demande>{*it};
}

ResultatEvaluation GestionnaireBourses::evaluerDemande(const std::string& idDemande) {
    auto demIt = std::find_if(demandes_.begin(), demandes_.end(),
                              [&idDemande](const Demande& d) { return d.id() == idDemande; });
    if (demIt == demandes_.end())
        throw ErreurBourses("Demande inconnue : " + idDemande);

    auto progOpt = trouverProgramme(demIt->codeProgramme());
    if (!progOpt.has_value())
        throw ErreurBourses("Programme inconnu : " + demIt->codeProgramme());

    const auto& criteres = progOpt->criteres();
    int score = 0;
    std::vector<std::string> nonSatisfaits;

    for (const auto& critere : criteres) {
        if (critere->estSatisfait(demIt->dossier())) {
            ++score;
        } else {
            nonSatisfaits.push_back(critere->description());
        }
    }

    if (criteres.empty()) nonSatisfaits.push_back("aucun critère défini");
    const bool eligible = !criteres.empty()
        && (score == static_cast<int>(criteres.size()));

    if (!eligible) demIt->changerStatut(StatutDemande::Refusee);

    ResultatEvaluation res{idDemande, eligible, score, std::move(nonSatisfaits)};
    evaluations_.push_back(res);
    return res;
}

std::vector<std::string> GestionnaireBourses::classerDemandes(
    const std::string& codeProgramme) const {
    struct Candidat {
        std::string idDemande;
        int score;
        Montant revenu;
        std::string matricule;
    };

    std::vector<Candidat> candidats;
    for (const auto& d : demandes_) {
        if (d.codeProgramme() != codeProgramme) continue;

        // Point 11 : on garde la DERNIÈRE évaluation de la demande, puis on vérifie si elle est éligible.
        const ResultatEvaluation* derniere = nullptr;
        for (const auto& e : evaluations_) {
            if (e.idDemande() == d.id()) derniere = &e;
        }
        if (derniere != nullptr && derniere->eligible()) {
            candidats.push_back(Candidat{d.id(), derniere->score(),
                                         d.dossier().revenuFamilial,
                                         d.dossier().matricule});
        }
    }

    // Point 8 : à score égal (tous les critères validés), on départage par revenu familial
    // croissant car l'aide sociale priorise les étudiants les plus modestes.
    // Pour une bourse d'excellence pure, on pourrait départager par moyenne décroissante.
    // Point 7 : dernier départage sur idDemande car le matricule identifie l'étudiant, pas la demande.
    std::sort(candidats.begin(), candidats.end(),
              [](const Candidat& a, const Candidat& b) {
                  if (a.score != b.score) return a.score > b.score;
                  if (!(a.revenu == b.revenu)) return a.revenu < b.revenu;
                  if (a.matricule != b.matricule) return a.matricule < b.matricule;
                  return a.idDemande < b.idDemande;
              });

    std::vector<std::string> ids;
    ids.reserve(candidats.size());
    for (const auto& c : candidats) ids.push_back(c.idDemande);
    return ids;
}

std::vector<std::string> GestionnaireBourses::selectionnerDemandes(
    const std::string& codeProgramme) {
    auto progOpt = trouverProgramme(codeProgramme);
    if (!progOpt.has_value())
        throw ErreurBourses("Programme inconnu : " + codeProgramme);
    const Programme& prog = *progOpt;
    if (!prog.estOuvert())
        throw ErreurBourses("Programme non ouvert : " + codeProgramme);

    Montant resteBudget = budgetRestant(codeProgramme);
    auto classement = classerDemandes(codeProgramme);
    std::vector<std::string> retenues;

    for (const auto& idDemande : classement) {
        auto deja = std::find(demandesRetenues_.begin(), demandesRetenues_.end(), idDemande);
        if (deja != demandesRetenues_.end()) continue;

        // Point 12 : vérifier que la demande existe AVANT de réduire le budget.
        auto demIt = std::find_if(demandes_.begin(), demandes_.end(),
                                  [&idDemande](const Demande& d) { return d.id() == idDemande; });
        if (demIt == demandes_.end()) continue;

        if (resteBudget < prog.montantUnitaire()) break;
        resteBudget = resteBudget - prog.montantUnitaire();

        demIt->changerStatut(StatutDemande::Acceptee);
        demandesRetenues_.push_back(idDemande);
        retenues.push_back(idDemande);
    }
    return retenues;
}

std::vector<Echeance> GestionnaireBourses::genererEcheancier(
    const std::string& idDemande, int nombreMensualites) {
    if (nombreMensualites < 1)
        throw ErreurBourses("Echeancier : nombre de mensualités >= 1");

    auto demIt = std::find_if(demandes_.begin(), demandes_.end(),
                              [&idDemande](const Demande& d) { return d.id() == idDemande; });
    if (demIt == demandes_.end())
        throw ErreurBourses("Echeancier : demande inconnue : " + idDemande);
    if (demIt->statut() != StatutDemande::Acceptee)
        throw ErreurBourses("Echeancier : la demande doit être acceptée");

    auto progOpt = trouverProgramme(demIt->codeProgramme());
    if (!progOpt.has_value())
        throw ErreurBourses("Echeancier : programme inconnu");

    echeances_.erase(
        std::remove_if(echeances_.begin(), echeances_.end(),
                       [&idDemande](const Echeance& e) { return e.idDemande() == idDemande; }),
        echeances_.end());

    const long long total = progOpt->montantUnitaire().valeur();
    const long long part = total / nombreMensualites;
    const long long reste = total % nombreMensualites;

    std::vector<Echeance> generees;
    generees.reserve(static_cast<std::size_t>(nombreMensualites));
    for (int m = 1; m <= nombreMensualites; ++m) {
        const long long montantMois = part + ((m == nombreMensualites) ? reste : 0LL);
        Echeance e{idDemande, m, Montant{montantMois}};
        generees.push_back(e);
        echeances_.push_back(e);
    }
    return generees;
}

Montant GestionnaireBourses::budgetRestant(const std::string& codeProgramme) const {
    auto progOpt = trouverProgramme(codeProgramme);
    if (!progOpt.has_value())
        throw ErreurBourses("Programme inconnu : " + codeProgramme);

    std::size_t nbRetenues = 0;
    for (const auto& id : demandesRetenues_) {
        auto demIt = std::find_if(demandes_.begin(), demandes_.end(),
                                  [&id](const Demande& d) { return d.id() == id; });
        if (demIt != demandes_.end() && demIt->codeProgramme() == codeProgramme)
            ++nbRetenues;
    }
    const long long utilise =
        static_cast<long long>(nbRetenues) * progOpt->montantUnitaire().valeur();
    return progOpt->budgetTotal() - Montant{utilise};
}

void GestionnaireBourses::ajouterDemandeRetenue(const std::string& idDemande) {
    if (std::find(demandesRetenues_.begin(), demandesRetenues_.end(), idDemande) == demandesRetenues_.end()) {
        demandesRetenues_.push_back(idDemande);
    }
}

void GestionnaireBourses::restaurerRetenue(const std::string& idDemande) {
    ajouterDemandeRetenue(idDemande);
}



} // namespace uin::bourses
