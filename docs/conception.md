# Dossier de conception : Bourses et aides sociales

Jalon 1 du projet intégrateur de POO en C++ moderne, Université Islamique du Niger.

| Membre | Compte GitHub | Partie |
|---|---|---|
| Amadou Moussa Amina | aminaa006 | A : domaine et critères |
| Aboubakar Mamane Konaté Yassine | yassinekonate11-sketch | B : cœur métier |
| Idrissa Bako Nana Farida | mufasa2030 | C : fichiers, versements, interface, qualité |

> **Statut : brouillon à valider ensemble à la réunion 1.** Les noms de classes et de méthodes sont une proposition. Les points marqués « À décider » (section 6) sont à compléter en équipe avant de rendre le document.

## 1. Périmètre

Le module `bourses` étend UIN-Campus **sans modifier le socle** : il relie ses objets aux étudiants par leur **matricule**. Le socle est le projet **UIN-Campus du cours** (le fil rouge) : l'équipe en choisit une version commune, copiée dans ce dépôt, que le module utilise sans la modifier.

**Ce que nous réalisons (niveau Base) :**

- **BRS-01** : définir des programmes d'aide (bourse d'excellence, bourse sociale, aide d'urgence) avec leurs critères et leurs montants ;
- **BRS-02** : déposer une demande pour un étudiant ;
- **BRS-03** : évaluer l'éligibilité (critères académiques, sociaux et administratifs) et lister les critères non satisfaits ;
- **BRS-04** : classer les demandes éligibles et attribuer l'aide jusqu'à épuisement du budget du programme ;
- **BRS-05** : suivre les versements (échéancier mensuel) ;
- sauvegarde et chargement en **CSV**, export CSV, menu en mode texte, rapport affiché à l'écran, programme de vérification.

**Ce que nous ne faisons pas :** le format JSON, les patrons de conception avancés, les templates, la concurrence et les autres éléments de l'Approfondissement. Nous les regarderons seulement si le niveau Base est complet.

## 2. Diagramme de classes

```mermaid
classDiagram
    class Critere {
        <<abstract>>
        +estSatisfait(Dossier) bool
        +description() string
    }
    Critere <|-- CritereMoyenne
    Critere <|-- CritereCredits
    Critere <|-- CritereSocial
    Critere <|-- CritereAdministratif

    class Dossier {
        +string matricule
        +double moyenne
        +int credits
        +double revenuFamilial
        +bool piecesCompletes
    }
    class Montant {
        -int valeur
    }
    class StatutDemande {
        <<enumeration>>
        EnAttente
        Acceptee
        Refusee
    }
    class TypeProgramme {
        <<enumeration>>
        Excellence
        Sociale
        Urgence
    }
    class Programme {
        -string nom
        -TypeProgramme type
        -Montant montant
        -Montant budget
    }
    class Demande {
        -string matricule
        -StatutDemande statut
    }
    class ResultatEvaluation {
        -bool eligible
        -criteresNonSatisfaits
    }
    class Attribution {
        -Montant montant
    }
    class Versement {
        -Montant montant
        -mois
    }
    class GestionnaireBourses
    class MenuConsole
    class DepotCsv

    Critere ..> Dossier : évalue
    Programme *-- Critere : possède
    Programme --> TypeProgramme
    Programme --> Montant
    Programme --> ResultatEvaluation : produit
    Demande *-- Dossier
    Demande --> StatutDemande
    Demande --> Programme : concerne
    Attribution --> Demande : porte sur
    Attribution --> Montant
    Attribution *-- Versement : échéancier
    Versement --> Montant
    GestionnaireBourses --> Programme : gère
    GestionnaireBourses --> Demande : classe
    GestionnaireBourses --> Attribution : crée
    MenuConsole --> GestionnaireBourses : appelle
    DepotCsv --> GestionnaireBourses : charge et sauvegarde
```

## 3. Les classes et leurs responsabilités

| Classe | Responsabilité | Responsable |
|---|---|---|
| `Montant` | somme d'argent en entier, jamais négative, avec les opérateurs `+`, `<` et `<<` | A |
| `StatutDemande` | `enum class` : en attente, acceptée, refusée | A |
| `Dossier` | données d'une demande : matricule, moyenne, crédits, revenu familial, pièces complètes (évite de dépendre du socle) | A |
| `Critere` | classe abstraite : un critère d'éligibilité, destructeur virtuel | A |
| `CritereMoyenne`, `CritereCredits`, `CritereSocial`, `CritereAdministratif` | les quatre critères concrets, chacun évalue le dossier à sa façon | A |
| Exceptions métier | au moins une exception dérivée de l'exception du socle (demande invalide, montant négatif) | A |
| `TypeProgramme` | `enum class` : excellence, sociale, urgence | B |
| `Programme` | un programme d'aide : nom, type, montant, budget, liste de critères | B |
| `Demande` | une demande : matricule, dossier, programme, statut | B |
| `ResultatEvaluation` | éligible ou non, avec la liste des critères non satisfaits | B |
| `Attribution` | une aide accordée à une demande, avec son échéancier | C |
| `Versement` | un versement mensuel d'une attribution | C |
| `GestionnaireBourses` | déposer, classer, attribuer jusqu'à épuisement du budget | B |
| `DepotCsv` | lecture, sauvegarde et export CSV | C |
| `MenuConsole` | menu en mode texte, saisies vérifiées, rapport à l'écran | C |

## 4. Invariants

Un invariant est une condition qui doit toujours être vraie pour un objet. Chaque classe aura un commentaire d'invariant dans son fichier `.hpp`.

- **`Montant`** : la valeur est toujours supérieure ou égale à 0. Une opération qui donnerait un résultat négatif est refusée par une exception.
- **`Programme`** : le nom n'est pas vide, le budget est supérieur ou égal à 0.
- **`Demande`** : le matricule n'est pas vide ; le statut de départ est `EnAttente` ; un statut `Acceptee` ou `Refusee` ne change plus.
- **`ResultatEvaluation`** : si l'étudiant est éligible, la liste des critères non satisfaits est vide ; sinon elle contient au moins un critère.
- **`Attribution`** : elle porte sur une demande acceptée ; la somme de ses versements est égale à son montant.
- **`GestionnaireBourses`** : la somme des attributions d'un programme ne dépasse jamais son budget.

## 5. Relations et propriété

Aucun `new` ni `delete` : la mémoire est gérée par les conteneurs et les pointeurs intelligents.

- Un `Programme` **possède** ses critères : `std::vector<std::unique_ptr<Critere>>`.
- Une `Demande` **désigne** l'étudiant par son **matricule**, sans le copier.
- Une `Demande` désigne son programme par son nom (ou un identifiant), sans en être propriétaire. *À décider.*
- Une `Attribution` **possède** ses `Versement`, stockés par valeur dans un `std::vector`.
- Le `GestionnaireBourses` possède les programmes, les demandes et les attributions. Il utilise la classe `Attribution`, écrite par C : son fichier `attribution.hpp` est fixé en équipe dès le début.
- `MenuConsole` et `DepotCsv` utilisent le gestionnaire, mais ne le possèdent pas.

## 6. Décisions à prendre en équipe

| Sujet | Décision |
|---|---|
| Règle de classement des demandes éligibles | À décider |
| Départage en cas d'égalité de rang | À décider |
| Critères et seuils de chaque programme | À décider |
| Colonnes des fichiers CSV (programmes, demandes, attributions) | À décider |
| Noms exacts des méthodes publiques de chaque classe | À décider |
| Programmes d'exemple pour les tests | À décider |
| Quel `uin-campus` sert de socle commun à l'équipe | À décider |
| Type du matricule dans `Demande` : `Matricule` du socle ou `std::string` | À décider |

## 7. Tests prévus (niveau Base)

Le programme de vérification affiche `[OK]` ou `[ECHEC]` pour chaque cas, avec au moins ceux-ci :

1. une moyenne **exactement égale** au seuil d'un critère ;
2. un **budget épuisé au milieu d'une égalité de rang** ;
3. un montant négatif refusé (cas d'erreur) ;
4. une demande avec un matricule vide refusée (cas d'erreur) ;
5. un **aller-retour fichier** : sauvegarder en CSV, recharger, comparer.

## 8. Répartition du travail

| Membre | Première livraison | Ensuite |
|---|---|---|
| **A : Amina** | `montant.hpp`, `dossier.hpp`, `critere.hpp` (même incomplets, pour débloquer B et C) | statuts, exceptions, critères concrets, tests de ses classes |
| **B : Yassine** | `programme.hpp`, `demande.hpp` | évaluation d'une demande, classement et attribution avec budget (le gestionnaire) |
| **C : Farida** | `CMakeLists.txt`, format CSV, `attribution.hpp` (avant la réunion 2, pour que B puisse l'utiliser) | `Attribution` et `Versement` (échéancier mensuel, BRS-05), sauvegarde et chargement, menu et rapport, programme de vérification, README |

Dépendances : B utilise les classes de A (`Critere`, `Montant`, `Dossier`) et de C (`Attribution`). A et C livrent donc leurs fichiers `.hpp` en premier, même incomplets.

Règles communes : une branche par tâche, une relecture avant chaque fusion (B relit A, C relit B, A relit C), le code compile sans avertissement, et aucun fichier du socle n'est modifié.
