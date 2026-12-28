# Dossier de conception : Bourses et aides sociales

Projet intégrateur de POO en C++ moderne, Université Islamique du Niger.
Version mise à jour selon le code réalisé.

| Membre | Compte GitHub | Partie |
|---|---|---|
| Amadou Moussa Amina | aminaa006 | A : domaine, critères, vérification |
| Aboubakar Mamane Konaté Yassine | yassinekonate11-sketch | B : cœur métier, conversion CSV |
| Idrissa Bako Nana Farida | mufasa2030 | C : fichiers CSV, menu, application |

## 1. Périmètre

Le module `bourses` étend UIN-Campus **sans modifier le socle**. Il désigne les étudiants par leur **matricule** (`std::string`) et garde dans un `Dossier` les données nécessaires à l'évaluation.

Réalisé (niveau Base) :

- **BRS-01** : définir des programmes d'aide avec leurs critères et leurs montants ;
- **BRS-02** : déposer une demande ;
- **BRS-03** : évaluer l'éligibilité et lister les critères non satisfaits ;
- **BRS-04** : classer les demandes éligibles et les retenir dans la limite du budget ;
- **BRS-05** : générer l'échéancier mensuel ;
- sauvegarde et chargement CSV (ces fichiers servent aussi d'export vers un tableur), menu en mode texte, rapport à l'écran, programme de vérification.

Non réalisé : JSON et éléments de l'Approfondissement.

## 2. Diagramme de classes

```mermaid
classDiagram
    class Critere {
        <<abstract>>
        +estSatisfait(Dossier) bool
        +description() string
        +versTexte() string
    }
    Critere <|-- CritereMoyenne
    Critere <|-- CritereCredits
    Critere <|-- CritereSocial
    Critere <|-- CritereAdministratif

    class Dossier {
        +string matricule
        +double moyenne
        +int credits
        +Montant revenuFamilial
        +bool piecesCompletes
    }
    class Programme {
        -string code
        -string nom
        -Montant montantUnitaire
        -Montant budgetTotal
        -string anneeAcademique
        -bool ouvert
    }
    class Demande {
        -string id
        -string codeProgramme
        -string dateSoumission
        -StatutDemande statut
    }
    class ResultatEvaluation {
        -bool eligible
        -int score
        -criteresNonSatisfaits
    }
    class Echeance {
        -string idDemande
        -int mois
        -Montant montantPrevu
        -bool payee
    }
    class GestionnaireBourses

    Critere ..> Dossier : évalue
    Programme o-- Critere : partage
    Demande *-- Dossier
    GestionnaireBourses *-- Programme
    GestionnaireBourses *-- Demande
    GestionnaireBourses *-- ResultatEvaluation
    GestionnaireBourses *-- Echeance
```

## 3. Éléments et responsabilités

| Élément | Responsabilité | Responsable |
|---|---|---|
| `Montant` | somme en FCFA, jamais négative ; opérateurs `+`, `-`, `<`, `==`, `<<` | A |
| `StatutDemande`, `libelle` | en attente, acceptée, refusée | A |
| `Dossier` | données évaluées d'une demande | A |
| `Critere` et ses 4 classes | critères moyenne, crédits, social, administratif | A |
| `creerCriteres`, `criteresVersTexte` | critères depuis et vers un texte | A |
| `ErreurBourses` | exception métier, dérivée de `std::runtime_error` | A |
| `Programme`, `Demande`, `ResultatEvaluation`, `Echeance` | objets du cœur métier | B |
| `GestionnaireBourses` | évaluer, classer, retenir, générer l'échéancier | B |
| `conversion_csv` | sauvegarder et charger tout le gestionnaire | B |
| `csv_bourses` | lire et écrire les fichiers CSV | C |
| `menu_bourses`, `app/main.cpp` | menu, saisies, affichage, rapport | C |
| `tests/verification.cpp` | cinq cas de vérification | A |

## 4. Invariants

- **`Montant`** : valeur supérieure ou égale à 0 ; sinon `std::invalid_argument`.
- **`Programme`** : code, nom et année non vides ; montant unitaire supérieur à 0 ; budget au moins égal au montant unitaire.
- **`Demande`** : identifiant, matricule, code du programme et date non vides ; statut de départ `EnAttente` ; un statut décidé ne change plus. L'évaluation passe une demande non éligible à `Refusee`.
- **`ResultatEvaluation`** : si la demande n'est pas éligible, la liste des critères non satisfaits n'est pas vide.
- **`Echeance`** : identifiant non vide, mois au moins égal à 1, montant supérieur à 0. La somme des échéances générées est égale au montant unitaire (la dernière prend le reste).
- **`GestionnaireBourses`** : pas de doublon de code ni d'identifiant ; le total attribué ne dépasse pas le budget.

## 5. Relations et propriété

Aucun `new` ni `delete`.

- Un `Programme` détient ses critères par `std::shared_ptr<Critere>`, car les programmes sont copiés (un `unique_ptr` l'interdirait).
- Une `Demande` contient son `Dossier` et désigne son programme par son code.
- Le `GestionnaireBourses` stocke programmes, demandes, évaluations, identifiants des demandes retenues et échéances par valeur dans des `std::vector`.
- Le menu appelle des actions (`ActionsMenuBourses`) définies dans `app/main.cpp`, qui utilisent le gestionnaire.

## 6. Décisions

| Sujet | Décision |
|---|---|
| Classement | demandes éligibles : score décroissant, puis revenu familial croissant |
| Égalité | matricule croissant, puis identifiant de demande |
| Critères et seuils | choisis pour chaque programme à sa définition |
| Dates | texte au format AAAA-MM-JJ, forme vérifiée à la saisie |
| Fichiers | `programmes.csv`, `demandes.csv`, `echeances.csv`, séparateur `;`, dossier `donnees/` |

Le score compte les critères satisfaits. Les demandes classées les satisfont tous : dans un même programme, c'est donc le revenu qui les départage en premier.

## 7. Évolutions depuis la première version

| Prévu | Réalisé | Raison |
|---|---|---|
| `Attribution` et `Versement` | `Echeance` et liste des demandes retenues | structure plus simple, suffisante pour l'échéancier |
| `TypeProgramme` | code et nom du programme | les critères suffisent à distinguer les aides |
| `DepotCsv`, `MenuConsole` | fonctions `csv_bourses`, `conversion_csv`, `menu_bourses` | pas d'état à conserver |
| critères en `unique_ptr` | critères en `shared_ptr` | copie des programmes |
| exceptions dérivées de celle du socle | `ErreurBourses`, dérivée de `std::runtime_error` | le module ne dépend pas du socle |
| socle utilisé par le module | aucune classe du socle utilisée ; matricule en `std::string` | les données évaluées sont saisies dans le `Dossier` |
| revenu familial en `double` | `Montant` | somme entière, jamais négative |

## 8. Vérification

1. Moyenne exactement égale au seuil.
2. Budget épuisé au milieu d'une égalité de rang.
3. Montant négatif refusé.
4. Demande avec matricule vide refusée.
5. Aller-retour CSV.

## 9. Organisation

Une branche par tâche et une Pull Request relue avant la fusion.

## 10. Limites

- Le module n'utilise aucune classe du socle : moyenne et crédits sont saisis à la main.
- L'existence du matricule dans le socle n'est pas vérifiée.
- La date n'est pas contrôlée sur le calendrier.
