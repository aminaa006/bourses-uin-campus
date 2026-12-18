#include "uincampus/bourses/programme.hpp"

#include <algorithm>

namespace uin::bourses {

Programme::Programme(std::string code, std::string nom, Montant montantUnitaire,
                     Montant budgetTotal, std::string anneeAcademique)
    : code_{std::move(code)},
      nom_{std::move(nom)},
      montantUnitaire_{montantUnitaire},
      budgetTotal_{budgetTotal},
      anneeAcademique_{std::move(anneeAcademique)} {
    if (code_.empty() || nom_.empty() || anneeAcademique_.empty()) {
        throw ErreurBourses("Programme : code, nom et annee ne peuvent pas etre vides");
    }
    if (montantUnitaire_.valeur() <= 0) {
        throw ErreurBourses("Programme : le montant unitaire doit etre strictement positif");
    }
    if (budgetTotal_ < montantUnitaire_) {
        throw ErreurBourses("Programme : le budget total doit couvrir au moins une bourse");
    }
}

void Programme::ajouterCritere(std::shared_ptr<Critere> critere) {
    if (!critere) {
        throw ErreurBourses("Programme : critere nul interdit");
    }
    criteres_.push_back(std::move(critere));
}

Demande::Demande(std::string id, Dossier dossier, std::string codeProgramme,
                 std::string dateSoumission)
    : id_{std::move(id)},
      dossier_{std::move(dossier)},
      codeProgramme_{std::move(codeProgramme)},
      dateSoumission_{std::move(dateSoumission)} {
    if (id_.empty() || codeProgramme_.empty() || dateSoumission_.empty() ||
        dossier_.matricule.empty()) {
        throw ErreurBourses("Demande : champs obligatoires manquants");
    }
}

ResultatEvaluation::ResultatEvaluation(std::string idDemande, bool eligible, int score,
                                       std::optional<std::string> motif)
    : idDemande_{std::move(idDemande)},
      eligible_{eligible},
      score_{score},
      motif_{std::move(motif)} {
    if (idDemande_.empty()) {
        throw ErreurBourses("ResultatEvaluation : idDemande vide");
    }
    if (!eligible_ && !motif_.has_value()) {
        throw ErreurBourses("ResultatEvaluation : motif requis en cas de refus");
    }
}

Attribution::Attribution(std::string idDemande, std::string codeProgramme,
                         std::string matricule, Montant montantAttribue,
                         std::size_t rang)
    : idDemande_{std::move(idDemande)},
      codeProgramme_{std::move(codeProgramme)},
      matricule_{std::move(matricule)},
      montantAttribue_{montantAttribue},
      rang_{rang} {
    if (montantAttribue_.valeur() <= 0) {
        throw ErreurBourses("Attribution : montant attribue doit etre > 0");
    }
    if (rang_ == 0) {
        throw ErreurBourses("Attribution : le rang commence a 1");
    }
}

Versement::Versement(std::string idDemande, Montant montantVerse,
                     std::string date, std::optional<std::string> reference)
    : idDemande_{std::move(idDemande)},
      montantVerse_{montantVerse},
      date_{std::move(date)},
      reference_{std::move(reference)} {
    if (idDemande_.empty()) {
        throw ErreurBourses("Versement : idDemande vide");
    }
    if (montantVerse_.valeur() <= 0) {
        throw ErreurBourses("Versement : montant verse doit etre > 0");
    }
    if (date_.empty()) {
        throw ErreurBourses("Versement : date vide");
    }
}

void GestionnaireBourses::ajouterProgramme(Programme programme) {
    for (const auto& p : programmes_) {
        if (p.code() == programme.code()) {
            throw ErreurBourses("Code programme deja existant : " + programme.code());
        }
    }
    programmes_.push_back(std::move(programme));
}

void GestionnaireBourses::ajouterDemande(Demande demande) {
    for (const auto& d : demandes_) {
        if (d.id() == demande.id()) {
            throw ErreurBourses("Id demande deja existant : " + demande.id());
        }
    }
    if (!trouverProgramme(demande.codeProgramme()).has_value()) {
        throw ErreurBourses("Programme inconnu pour la demande : " + demande.codeProgramme());
    }
    demandes_.push_back(std::move(demande));
}

std::optional<Programme> GestionnaireBourses::trouverProgramme(
    const std::string& code) const {
    auto it = std::find_if(programmes_.begin(), programmes_.end(),
                           [&code](const Programme& p) { return p.code() == code; });
    return (it == programmes_.end()) ? std::nullopt : std::optional<Programme>{*it};
}

std::optional<Demande> GestionnaireBourses::trouverDemande(
    const std::string& id) const {
    auto it = std::find_if(demandes_.begin(), demandes_.end(),
                           [&id](const Demande& d) { return d.id() == id; });
    return (it == demandes_.end()) ? std::nullopt : std::optional<Demande>{*it};
}

ResultatEvaluation GestionnaireBourses::evaluerDemande(const std::string& idDemande) {
    auto demIt = std::find_if(demandes_.begin(), demandes_.end(),
                              [&idDemande](const Demande& d) { return d.id() == idDemande; });
    if (demIt == demandes_.end()) {
        throw ErreurBourses("Demande inconnue : " + idDemande);
    }

    auto progOpt = trouverProgramme(demIt->codeProgramme());
    if (!progOpt.has_value()) {
        throw ErreurBourses("Programme inconnu : " + demIt->codeProgramme());
    }

    const auto& criteres = progOpt->criteres();
    int score = 0;
    std::string motifsEchec;

    for (const auto& critere : criteres) {
        if (critere->estSatisfait(demIt->dossier())) {
            ++score;
        } else {
            if (!motifsEchec.empty()) {
                motifsEchec += " ; ";
            }
            motifsEchec += critere->description();
        }
    }

    const bool eligible =
        !criteres.empty() && (score == static_cast<int>(criteres.size()));

    std::optional<std::string> motif;
    if (!eligible) {
        motif = motifsEchec.empty() ? "Aucun critere defini pour ce programme"
                                    : motifsEchec;
        demIt->changerStatut(StatutDemande::Refusee);
    }

    ResultatEvaluation res{idDemande, eligible, score, motif};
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

        const ResultatEvaluation* derniere = nullptr;
        for (const auto& e : evaluations_) {
            if (e.idDemande() == d.id() && e.eligible()) {
                derniere = &e;
            }
        }
        if (derniere != nullptr) {
            candidats.push_back(Candidat{d.id(), derniere->score(),
                                         d.dossier().revenuFamilial,
                                         d.dossier().matricule});
        }
    }

    std::sort(candidats.begin(), candidats.end(),
              [](const Candidat& a, const Candidat& b) {
                  if (a.score != b.score) return a.score > b.score;
                  if (!(a.revenu == b.revenu)) return a.revenu < b.revenu;
                  return a.matricule < b.matricule;
              });

    std::vector<std::string> ids;
    ids.reserve(candidats.size());
    for (const auto& c : candidats) ids.push_back(c.idDemande);
    return ids;
}

std::vector<Attribution> GestionnaireBourses::attribuerBourses(
    const std::string& codeProgramme) {
    auto progOpt = trouverProgramme(codeProgramme);
    if (!progOpt.has_value()) {
        throw ErreurBourses("Programme inconnu : " + codeProgramme);
    }
    const Programme& prog = *progOpt;
    if (!prog.estOuvert()) {
        throw ErreurBourses("Programme non ouvert : " + codeProgramme);
    }

    Montant resteBudget = budgetRestant(codeProgramme);
    auto classement = classerDemandes(codeProgramme);
    std::vector<Attribution> nouvelles;

    std::size_t rang = 1;
    for (const auto& idDemande : classement) {
        auto deja = std::find_if(
            attributions_.begin(), attributions_.end(),
            [&idDemande](const Attribution& a) { return a.idDemande() == idDemande; });
        if (deja != attributions_.end()) {
            ++rang;
            continue;
        }

        if (resteBudget < prog.montantUnitaire()) {
            break;
        }
        resteBudget = resteBudget - prog.montantUnitaire();

        auto demOpt = trouverDemande(idDemande);
        if (!demOpt.has_value()) {
            continue;
        }

        Attribution attr{idDemande, codeProgramme, demOpt->dossier().matricule,
                         prog.montantUnitaire(), rang};
        nouvelles.push_back(attr);
        attributions_.push_back(attr);

        auto demIt = std::find_if(demandes_.begin(), demandes_.end(),
                                  [&idDemande](const Demande& d) { return d.id() == idDemande; });
        if (demIt != demandes_.end()) {
            demIt->changerStatut(StatutDemande::Acceptee);
        }
        ++rang;
    }
    return nouvelles;
}

void GestionnaireBourses::enregistrerVersement(
    const std::string& idDemande, Montant montant,
    const std::string& date, std::optional<std::string> reference) {
    auto attrIt = std::find_if(
        attributions_.begin(), attributions_.end(),
        [&idDemande](const Attribution& a) {
            return a.idDemande() == idDemande && !a.estAnnulee();
        });
    if (attrIt == attributions_.end()) {
        throw ErreurBourses("Attribution introuvable pour la demande : " + idDemande);
    }

    Montant dejaVerse{0};
    for (const auto& v : versements_) {
        if (v.idDemande() == idDemande) {
            dejaVerse = dejaVerse + v.montantVerse();
        }
    }

    Montant reste = attrIt->montantAttribue() - dejaVerse;
    if (reste < montant) {
        throw ErreurBourses("Versement refuse : depasse le montant restant du");
    }
    versements_.emplace_back(idDemande, montant, date, std::move(reference));
}

Montant GestionnaireBourses::budgetRestant(
    const std::string& codeProgramme) const {
    auto progOpt = trouverProgramme(codeProgramme);
    if (!progOpt.has_value()) {
        throw ErreurBourses("Programme inconnu : " + codeProgramme);
    }
    Montant utilise{0};
    for (const auto& a : attributions_) {
        if (a.codeProgramme() == codeProgramme && !a.estAnnulee()) {
            utilise = utilise + a.montantAttribue();
        }
    }
    return progOpt->budgetTotal() - utilise;
}

} // namespace uin::bourses
