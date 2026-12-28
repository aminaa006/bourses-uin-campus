# Rapport de projet : Module Bourses et aides sociales

**UIN-Campus, sujet 7. Programmation orientée objet en C++ moderne, année universitaire 2026-2027**

**Équipe :** Amadou Moussa Amina (`aminaa006`), Konaté Yassine (`yassinekonate11-sketch`), Idrissa Bako Nana Farida (`mufasa2030`)

**Dépôt :** https://github.com/aminaa006/bourses-uin-campus

---

## 1. Introduction

### 1.1 Contexte et objectif

Le projet intégrateur consiste à étendre l'application UIN-Campus, construite au fil du cours, avec un module métier. Notre sujet est la gestion des **bourses et aides sociales**. Le service des œuvres universitaires reçoit des demandes d'étudiants, vérifie leur éligibilité, classe les demandes et attribue l'aide dans la limite d'un budget.

Le module est développé en C++23 dans le dossier `modules/bourses/`, dans l'espace de noms `uin::bourses`. Il ne modifie pas le code du socle.

### 1.2 Périmètre réalisé (niveau Base)

| Exigence | Réalisation |
|---|---|
| BRS-01 : programmes d'aide avec critères et montants | classe `Programme` |
| BRS-02 : déposer une demande | classes `Demande` et `Dossier` |
| BRS-03 : évaluer et lister les critères non satisfaits | classe `ResultatEvaluation` |
| BRS-04 : classer et attribuer dans la limite du budget | `classerDemandes`, `selectionnerDemandes` |
| BRS-05 : échéancier mensuel | classe `Echeance`, `genererEcheancier` |
| Persistance et interface | trois fichiers CSV, menu console, rapport à l'écran |
| Vérification | programme `verification` (cinq cas) |

BRS-02 et BRS-03 sont réalisés avec une limite importante : l'étudiant est désigné par son matricule, et sa moyenne et ses crédits sont saisis à la main au lieu d'être lus dans le socle.

Nous n'avons pas traité l'Approfondissement (JSON, patrons de conception, templates, concurrence, tests GoogleTest).

### 1.3 Organisation de l'équipe

| Membre | Partie |
|---|---|
| Amina | A : `Montant`, `Dossier`, critères, `StatutDemande`, `ErreurBourses`, programme de vérification |
| Yassine | B : `Programme`, `Demande`, `ResultatEvaluation`, `Echeance`, `GestionnaireBourses`, conversion CSV |
| Farida | C : CMake du module, fichiers CSV, menu console, application |

Nous avons travaillé sur un dépôt GitHub commun, avec une branche par tâche et des Pull Requests à relire avant la fusion.

---

## 2. Analyse

### 2.1 Acteur et cas d'utilisation

L'acteur principal est l'agent du service des œuvres universitaires. Il utilise le menu pour :

1. définir un programme, qui est ouvert aussitôt ;
2. déposer la demande d'un étudiant ;
3. évaluer une demande ;
4. classer et retenir les demandes d'un programme ;
5. générer l'échéancier d'une demande acceptée ;
6. afficher le rapport ;
7. sauvegarder les données ;
8. les recharger.

### 2.2 Règles métier

- **Programme.** Il a un code, un nom, un montant par bénéficiaire, un budget total, une année académique, un état ouvert ou fermé et des critères.
- **Critères.** Moyenne minimale, crédits minimaux, revenu familial maximal et pièces complètes. Chaque programme choisit les siens.
- **Éligibilité.** Une demande est éligible si elle satisfait **tous** les critères. Sinon, **tous** les critères manqués sont listés et la demande passe à « Refusée ». Un programme sans critère ne rend aucune demande éligible.
- **Statut.** Une demande est « En attente » au dépôt. Une fois « Acceptée » ou « Refusée », son statut ne change plus.
- **Classement.** Les demandes éligibles sont triées par score décroissant, puis revenu familial croissant, puis matricule, puis identifiant de demande. L'identifiant est unique, donc l'ordre est toujours le même.
- **Budget.** On retient les demandes dans l'ordre tant que le budget restant couvre le montant unitaire. Une demande éligible non retenue reste « En attente ».
- **Échéancier.** Le montant est divisé en mensualités égales, et la dernière prend le reste. Ainsi, 50 000 FCFA sur trois mois donnent 16 666, 16 666 et 16 668 FCFA.

Comme le score compte les critères satisfaits, toutes les demandes éligibles d'un même programme ont le même score. C'est donc le revenu qui les départage en premier.

### 2.3 Cas limites

- Une moyenne exactement égale au seuil est acceptée.
- Un budget épuisé au milieu d'une égalité de rang est départagé par le matricule.
- Un montant négatif, une demande sans matricule ou un échéancier pour une demande non acceptée sont refusés.

---

## 3. Conception

### 3.1 Architecture

```text
bourses-uin-campus/
├── include/, src/, app/        <- socle UIN-Campus
├── modules/bourses/
│   ├── CMakeLists.txt
│   ├── include/uincampus/bourses/
│   ├── src/
│   ├── app/main.cpp
│   ├── tests/verification.cpp
│   └── essais/
├── docs/                       <- conception.md, rapport.md
└── README.md
```

On distingue quatre parties : le domaine (classes et règles), la persistance CSV, le menu et l'application qui les assemble.

### 3.2 Diagramme de classes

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
    Critere ..> Dossier : évalue
    Programme o-- Critere : partage
    Demande *-- Dossier
    Demande --> StatutDemande
    GestionnaireBourses *-- Programme
    GestionnaireBourses *-- Demande
    GestionnaireBourses *-- ResultatEvaluation
    GestionnaireBourses *-- Echeance
```

### 3.3 Responsabilités et invariants

| Élément | Responsabilité | Invariant |
|---|---|---|
| `Montant` | somme entière en FCFA, opérateurs `+`, `-`, `<`, `==`, `<<` | jamais négatif |
| `Dossier` | données évaluées d'une demande | simple regroupement de données |
| `Critere` | classe abstraite d'une règle | aucun état propre |
| `CritereMoyenne` | moyenne minimale | seuil entre 0 et 20 |
| `CritereCredits` | crédits minimaux | minimum positif ou nul |
| `CritereSocial` | revenu maximal, plafond inclus | plafond de type `Montant` |
| `CritereAdministratif` | pièces complètes | aucun état propre |
| `Programme` | programme et ses critères | code, nom et année non vides ; montant positif ; budget au moins égal au montant |
| `Demande` | demande d'un étudiant | identifiant, matricule, programme et date non vides ; statut figé après décision |
| `ResultatEvaluation` | éligibilité, score, critères manqués | un refus a au moins un critère manqué |
| `Echeance` | une mensualité | mois au moins égal à 1 ; montant positif |
| `GestionnaireBourses` | évaluer, classer, retenir, échéancier | pas de doublon ; budget jamais dépassé |

### 3.4 Relations, propriété et polymorphisme

Le code n'utilise aucun `new` ni `delete`.

- **Polymorphisme.** Le gestionnaire parcourt les critères d'un programme et appelle `estSatisfait`. Chaque classe dérivée applique sa règle. Ajouter un critère demande une nouvelle classe, sa lecture dans `creerCritere`, et aucun changement dans la boucle d'évaluation. C'est pourquoi nous avons choisi une hiérarchie de classes.
- **`shared_ptr`.** Un programme est copié, par exemple quand `trouverProgramme` le renvoie dans un `std::optional`. Un `unique_ptr` interdirait cette copie. Les copies partagent les critères, qui ne changent pas après leur création.
- **Composition.** Une `Demande` contient son `Dossier`. Le gestionnaire conserve ses objets par valeur dans des `std::vector`.
- **Identifiants.** Une demande désigne son programme par son code et l'étudiant par son matricule. Aucune référence ne peut ainsi devenir pendante.
- **Menu.** Il reçoit ses actions sous forme de `std::function<bool()>` (structure `ActionsMenuBourses`). Il ne dépend donc pas du gestionnaire.

### 3.5 Gestion des erreurs

Les erreurs métier lancent `ErreurBourses`, dérivée de `std::runtime_error`. Un montant négatif lance `std::invalid_argument`. Le menu attrape ces exceptions, affiche leur message et continue. `std::optional` sert quand un programme ou une demande peut ne pas exister.

Le chargement construit d'abord un nouveau gestionnaire. Il ne remplace l'ancien que si tout réussit : un fichier invalide ne détruit donc pas les données en mémoire.

Un choix de menu non numérique ou hors limites est signalé. Une fin d'entrée au menu quitte avec le code 2.

### 3.6 Persistance CSV

Les fichiers sont écrits dans `donnees/`, avec le séparateur `;` et une ligne de titres.

| Fichier | Colonnes |
|---|---|
| `programmes.csv` | code, nom, montant_unitaire, budget_total, annee, ouvert, criteres |
| `demandes.csv` | id, matricule, code_programme, date, moyenne, credits, revenu_familial, pieces_completes, statut |
| `echeances.csv` | id_demande, mois, montant_prevu, payee |

Les critères sont écrits sur une ligne, par exemple `moyenne=12|pieces`, puis recréés au chargement.

La persistance a deux niveaux. `csv_bourses` lit et écrit des structures simples et contrôle le nombre de colonnes et les types. `conversion_csv` transforme ces lignes en objets métier, qui vérifient leurs invariants, et restaure les demandes retenues pour retrouver le budget restant.

### 3.7 Écarts avec le dossier de conception initial

| Prévu | Réalisé | Raison |
|---|---|---|
| `Attribution` et `Versement` | `Echeance` et liste des demandes retenues | structure plus simple, sans doublon |
| `TypeProgramme` | code et nom du programme | les critères distinguent les aides |
| `DepotCsv`, `MenuConsole` | fonctions de persistance et de menu | pas d'état à conserver |
| `unique_ptr<Critere>` | `shared_ptr<Critere>` | programmes copiables |
| revenu en `double` | `Montant` | somme entière et positive |
| exceptions dérivées de celle du socle | dérivées de `std::runtime_error` | module indépendant du socle |
| lien avec le socle | aucune classe du socle utilisée | données saisies dans le `Dossier` |

---

## 4. Réalisation

### 4.1 Déroulement

Le dépôt a été créé le 11 décembre 2026. Le domaine et une première version du cœur métier ont suivi à partir du 15, puis les critères, la persistance et le menu. L'intégration s'est terminée le 28 décembre.

| Pull Request | Contenu | Responsable |
|---|---|---|
| #1 et #2 | domaine, statut, exception | Amina |
| #3 | CMake du module | Farida |
| #4 | cœur métier | Yassine |
| #5 | `Attribution`, `Versement` (abandonnée) | Farida |
| #6 et #9 | critères concrets, vérification | Amina |
| #7, #8, #10 et #11 | CSV, menu, année en texte, application | Farida |
| #12 | conversion entre gestionnaire et CSV | Yassine |

### 4.2 Points techniques remarquables

- `Montant` protège une seule fois la règle « jamais négatif », pour tout le module.
- Le tri applique quatre niveaux de départage, ce qui le rend déterministe.
- Une nouvelle génération d'échéancier remplace l'ancienne, sans créer de doublons.
- La sauvegarde et le rechargement conservent critères, statuts, retenues et échéances.

### 4.3 Difficultés et solutions

1. **Module absent de la compilation.** La racine ignorait le module. Nous avons ajouté `add_subdirectory(modules/bourses)`.
2. **Dépôt distant mal configuré.** Le dépôt local de Yassine pointait vers un autre fork et GitHub demandait un jeton d'accès. Elle a corrigé `origin` et créé ce jeton.
3. **Classes en double.** `Attribution` et `Versement` ont été remplacées par `Echeance`.
4. **Erreurs après modification.** L'ouverture d'un `namespace` avait été supprimée et `ajouterEcheance` écrite deux fois. Le code a été restauré et nettoyé.
5. **Type de l'année.** Le passage de `int` à `std::string` a demandé d'adapter la vérification et la conversion.
6. **Signatures différentes.** `p.annee()` et `d.date()` n'existaient pas. Farida a utilisé `anneeAcademique()` et `dateSoumission()`.
7. **Choix 7 et 8 incomplets.** La première version ne sauvegardait ni critères ni échéances et ne rechargeait rien. Elle a été remplacée par la conversion complète.

La leçon principale est de fixer les noms des classes et des fonctions avant de coder, puis de tester un scénario complet, et pas seulement chaque partie séparément.

---

## 5. Qualité et tests

### 5.1 Compilation

Le projet compile avec GCC 14.2 et les options `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`, sans avertissement. La configuration `debug` active AddressSanitizer et UBSan. Chaque classe porte un commentaire sur son rôle et son invariant.

Dans le socle, seule une ligne a été ajoutée au `CMakeLists.txt` de la racine.

### 5.2 Programme de vérification

| Cas | Type | Résultat |
|---|---|---|
| Moyenne exactement égale au seuil | limite | OK |
| Budget épuisé au milieu d'une égalité de rang | limite | OK |
| Montant négatif refusé | erreur | OK |
| Demande avec matricule vide refusée | erreur | OK |
| Aller-retour CSV | fichier | OK |

Le programme affiche `0 echec(s) sur 5 cas`. Le cinquième cas vérifie la couche CSV. Nous avons aussi testé à la main un scénario complet avec sauvegarde, redémarrage et chargement.

### 5.3 Scénario de démonstration

Programme `SOC` : montant 50 000 FCFA, budget 100 000 FCFA, critères `moyenne=12|pieces`.

| Demande | Moyenne | Pièces | Revenu | Résultat |
|---|---|---|---|---|
| D1 | 14 | oui | 80 000 | acceptée |
| D2 | 14 | oui | 80 000 | acceptée |
| D3 | 14 | oui | 80 000 | en attente (budget épuisé) |
| D4 | 9 | non | 80 000 | refusée (deux critères manqués) |
| D5 | 12 | oui | 90 000 | éligible, en attente |

Le budget restant est nul. L'échéancier de D1 sur trois mois totalise 50 000 FCFA. Celui de D4 est refusé avec le message « la demande doit être acceptée ».

---

## 6. Bilan

### 6.1 Ce qui est réalisé

Les cinq fonctionnalités du sujet sont accessibles depuis le menu, avec la sauvegarde, le chargement et le programme de vérification. Les limites ci-dessous restent à corriger.

### 6.2 Limites connues

- Le module n'utilise pas les classes du socle. L'existence du matricule n'est pas vérifiée.
- La date est contrôlée sur sa forme (AAAA-MM-JJ) à la saisie, pas sur le calendrier.
- Une valeur non numérique dans une action affiche un message peu clair (`stoll`) et l'action est abandonnée, sans redemander la saisie.
- En cas de fichier invalide, l'application affiche seulement un échec général, sans le fichier ni la cause.
- Au chargement, un statut inconnu est lu comme « En attente ».
- Un `;` saisi dans un nom casserait le fichier CSV.
- La sauvegarde écrit directement dans les fichiers : une interruption peut les abîmer.
- Les résultats d'évaluation ne sont pas sauvegardés : une demande en attente doit être réévaluée avant un nouveau classement.

### 6.3 Ce que nous avons appris

- L'héritage et le polymorphisme avec une classe abstraite.
- La protection des invariants par les constructeurs.
- Les exceptions métier et la surcharge d'opérateurs.
- Le travail d'équipe avec Git : branches, Pull Requests et conflits.

### 6.4 Perspectives

Relier le module aux étudiants et aux notes du socle, redemander les saisies invalides, détailler les erreurs de chargement, puis ajouter le JSON, des critères composables et des tests automatisés.

---

## Annexes

### Annexe A : demandes de modification du socle

Aucune.

### Annexe B : déclaration d'usage d'outils d'assistance

| Membre | Outil | Usage | Parties concernées |
|---|---|---|---|
| Amina | Claude (Anthropic) | explications, squelettes de code, relecture de Pull Requests, tests, rédaction | partie A, vérification, README, conception, journal, rapport |
| Yassine | ChatGPT | conception du diagramme, écriture et débogage du code, aide avec Git et la documentation | partie B et conversion CSV |
| Farida | Gemini (Google) | débogage C++, vérification du branchement CSV, aide avec Git et la Pull Request #11, organisation du rapport et révision pour l'oral ; correction des choix 7 et 8 proposée par Claude | partie C |

L'équipe reste responsable du code livré.

### Annexe C : sources

- Supports du cours « POO C++ moderne » (UIN-Campus).
- Cahier des charges du projet intégrateur, sujet 7.
