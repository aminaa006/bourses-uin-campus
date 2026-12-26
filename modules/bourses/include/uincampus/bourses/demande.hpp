#pragma once
#include <string>
#include "uincampus/bourses/dossier.hpp"
#include "uincampus/bourses/erreurs.hpp"
#include "uincampus/bourses/statut.hpp"

namespace uin::bourses {

/// Demande de bourse (étudiant référencé par matricule).
/// Invariant : id, codeProgramme, date, matricule non vides ;
/// le statut ne peut plus changer dès qu'il n'est plus EnAttente.
class Demande {
public:
    Demande(std::string id, Dossier dossier, std::string codeProgramme, std::string dateSoumission);
    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const Dossier& dossier() const noexcept { return dossier_; }
    [[nodiscard]] const std::string& codeProgramme() const noexcept { return codeProgramme_; }
    [[nodiscard]] const std::string& dateSoumission() const noexcept { return dateSoumission_; }
    [[nodiscard]] StatutDemande statut() const noexcept { return statut_; }
    void changerStatut(StatutDemande nouveau);
private:
    std::string id_, codeProgramme_, dateSoumission_;
    Dossier dossier_;
    StatutDemande statut_{StatutDemande::EnAttente};
};

} // namespace uin::bourses
