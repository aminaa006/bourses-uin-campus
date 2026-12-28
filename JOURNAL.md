# Journal de bord : module Bourses et aides sociales

| Membre | Partie |
|---|---|
| Amadou Moussa Amina | A : domaine, critères, vérification |
| Konaté Yassine | B : cœur métier, conversion CSV |
| Idrissa Bako Nana Farida | C : CMake, fichiers CSV, menu, application |

## Semaine du 7 décembre 2026

### Travail réalisé
- **Amina** (11/12) : création du dépôt et du README.

### Difficultés et solutions
- **Amina** (11/12) : confusion entre son `uin-campus` du cours et le dépôt de l'équipe. Elle a créé un dépôt dédié `bourses-uin-campus`, puis y a copié le socle avec `rsync`, sans reprendre l'historique du cours.

## Semaine du 14 décembre

### Travail réalisé
- **Amina** (15-16/12) : ajout du socle et du dossier de conception ; `Montant`, `Dossier`, `Critere` et leurs essais (PR #1) ; `StatutDemande` et `ErreurBourses`.
- **Yassine** (18/12) : lecture du cahier des charges, branche `partie-b/programme`, première version du cœur métier.
- **Farida** (18/12) : CMake du module, ajouté au CMake racine.

### Difficultés et solutions
- **Yassine** : mauvais dépôt distant et authentification GitHub refusée. Elle a corrigé `origin` et créé un jeton d'accès.
- **Amina** (15/12) : le terminal restait bloqué à `>` après une commande `cat > fichier << 'EOF'`, parce que la ligne `EOF` avait une espace après. Elle a quitté avec Ctrl + C, puis a écrit les fichiers dans VS Code.
- **Amina** (15/12) : erreurs de logique dans `Montant` (`>=` au lieu de `<` dans le constructeur, `&&` au lieu de `+`). Elle a compris que l'invariant « jamais négatif » refuse `< 0` et non `<= 0`, car 0 est un montant valide.
- **Amina** (vers le 18/12) : à la relecture, `unknown target 'essai_bourses'`. Elle a repéré qu'il manquait `add_subdirectory(modules/bourses)` dans le CMake racine, et la ligne a été ajoutée.
- **Amina** (19/12) : sa Pull Request A2 s'est retrouvée fermée sans être fusionnée. Elle l'a rouverte avec « Reopen pull request » après avoir vérifié que la branche n'était pas supprimée.
- **Amina** (vers le 20/12) : dépôt Git local corrompu (fichiers internes vides, `bad object HEAD`) après un arrêt brutal de la machine virtuelle. Elle a gardé une sauvegarde, supprimé les fichiers vides sans succès, puis cloné une copie neuve depuis GitHub et vérifié par `diff` qu'aucun fichier n'était perdu.

## Semaine du 21 décembre

### Travail réalisé
- **Amina** (22-26/12) : fusion des statuts et exceptions (PR #2), quatre critères concrets, relecture du code de Yassine.
- **Yassine** (22-27/12) : corrections après relecture, classes en fichiers séparés, statut final figé, liste des critères non satisfaits, échéancier, `ajouterEcheance` pour le CSV.
- **Farida** (23/12) : fusion du CMake (PR #3).
- **Farida** (27/12) : persistance CSV (PR #7) et menu console.

### Décision
- `Attribution` et `Versement` sont remplacées par `Echeance`.

### Difficultés et solutions
- **Yassine** : erreurs de compilation après la suppression accidentelle de l'ouverture du `namespace` et un doublon de `ajouterEcheance`. Le code a été restauré et nettoyé.
- **Yassine** : des cas limites manquaient aux essais (moyenne à 12.0, égalité à trois). Ils ont été ajoutés.
- **Farida** : il fallait séparer les lignes brutes du CSV des objets métier, d'où les structures `ProgrammeCsv`, `DemandeCsv` et `EcheanceCsv`.
- **Amina** (27/12) : plus de 30 erreurs de compilation après avoir collé le contenu de l'essai dans `critere.hpp`. Elle a lu seulement la première erreur, vérifié le fichier avec `head` et `sed`, puis recollé le bon contenu en ouvrant le fichier avec `code`.
- **Amina** : conflit de noms possible entre sa classe `CritereMoyenne` et la classe de test de Yassine. Elle a demandé de la renommer en `CritereMoyenneTest`.

## Semaine du 28 décembre

### Travail réalisé
- **Yassine** : fusion du cœur métier (PR #4) ; conversion entre le gestionnaire et le CSV avec `restaurerRetenue` (PR #12).
- **Farida** : menu à huit choix (PR #8) ; année académique en texte (PR #10) ; application `uin-bourses` et choix 7 et 8 (PR #11).
- **Amina** : sauvegarde des critères en texte (PR #6), programme de vérification (PR #9), README et dossier de conception.

### Difficultés et solutions
- **Yassine et Farida** : le champ `annee` est passé de `int` à `std::string`, ce qui a demandé d'adapter la vérification et la conversion.
- **Yassine** : conflit dans `CMakeLists.txt` à la fusion de `main`, résolu à la main.
- **Farida** : `p.annee()` et `d.date()` n'existaient pas. Elle les a remplacés par `anneeAcademique()` et `dateSoumission()`.
- **Farida** : la première version des choix 7 et 8 ne sauvegardait ni critères ni échéances et ne rechargeait rien. Ils utilisent maintenant la conversion de Yassine.

## Limite restante
- Le module n'utilise pas les classes du socle.

## Aide reçue
- **Amina** : aide d'un assistant (Claude, Anthropic) pour les explications du cours, les squelettes de code à compléter, la relecture et la vérification des Pull Requests, et la rédaction (conception, rapport). Voir l'annexe B du rapport.
