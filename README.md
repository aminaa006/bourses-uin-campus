# UIN-Campus : Bourses et aides sociales

Projet intégrateur de POO en C++ moderne (sujet 7), Université Islamique du Niger.
Le module gère des programmes d'aide, les demandes des étudiants, l'évaluation de l'éligibilité,
le classement dans la limite du budget et l'échéancier des versements.
Les données se sauvegardent et se rechargent en CSV.

## Équipe

| Membre | Compte GitHub | Partie |
|---|---|---|
| Amadou Moussa Amina | aminaa006 | Domaine, critères, programme de vérification |
| Konaté Yassine | yassinekonate11-sketch | Cœur métier, conversion CSV du gestionnaire |
| Idrissa Bako Nana Farida | mufasa2030 | Fichiers CSV, menu console, application |

## Prérequis

Un compilateur C++23, CMake (avec presets) et Ninja.

## Construction et lancement

Depuis la racine du dépôt :

```bash
cmake --preset debug
cmake --build --preset debug
./build/debug/modules/bourses/uin-bourses
```

## Vérification

```bash
./build/debug/modules/bourses/verification
```

Résultat attendu : cinq lignes `[OK]`, puis `0 echec(s) sur 5 cas`.

| Cas | Type |
|---|---|
| Moyenne exactement égale au seuil | limite |
| Budget épuisé au milieu d'une égalité de rang | limite |
| Montant négatif refusé | erreur |
| Demande avec matricule vide refusée | erreur |
| Aller-retour CSV | fichier |

## Utilisation

| Choix | Action |
|---|---|
| 1 | Définir un programme (il est ouvert aussitôt) |
| 2 | Déposer une demande |
| 3 | Évaluer une demande |
| 4 | Classer et retenir |
| 5 | Générer l'échéancier |
| 6 | Afficher le rapport |
| 7 | Sauvegarder en CSV |
| 8 | Charger depuis le CSV |
| 0 | Quitter |

### Exemple

1. Choix 1 : code `SOC`, montant `50000`, budget `100000`, année `2026-2027`, critères `moyenne=12`.
2. Choix 2 : déposer trois demandes pour `SOC`, avec une moyenne de `14`.
3. Choix 3 : évaluer chacune des trois demandes.
4. Choix 4 : classer `SOC`. Deux demandes sont retenues, le budget restant est nul.
5. Choix 6 : afficher le rapport.

### Critères

Ils se saisissent sur une ligne, séparés par `|` : `moyenne=12|credits=30|revenu=80000|pieces`.

### Classement

Seules les demandes qui satisfont tous les critères sont classées, par nombre de critères
satisfaits, puis revenu familial croissant, puis matricule, puis identifiant de demande.

## Données

Le choix 7 écrit trois fichiers dans le dossier `donnees/`, créé à l'endroit d'où le programme est lancé.
Le séparateur est `;` et la première ligne donne les titres des colonnes.

| Fichier | Colonnes |
|---|---|
| `programmes.csv` | code, nom, montant_unitaire, budget_total, annee, ouvert, criteres |
| `demandes.csv` | id, matricule, code_programme, date, moyenne, credits, revenu_familial, pieces_completes, statut |
| `echeances.csv` | id_demande, mois, montant_prevu, payee |

## Limites connues

- L'existence du matricule dans le socle n'est pas vérifiée.
- La date est contrôlée sur sa forme (AAAA-MM-JJ), pas sur le calendrier.
- Dans un même programme, les demandes éligibles ont le même score : le revenu les départage en premier.

## Documentation

- [`docs/conception.md`](docs/conception.md) : dossier de conception.
