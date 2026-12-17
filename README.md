# SNAKEMAC

Implémentation du jeu classique **Snake** exécutable directement dans un terminal en C++.

[Lien du sujet](https://dsmte.github.io/Learn--cpp_programming/Subjects/IMAC2029/S1/Sujet)

## Aperçu du jeu

![Aperçu du jeu - menu](img/Screenshot%20From%202026-12-17%2020-52-59.png)

![Aperçu du jeu - partie en cours](img/Screenshot%20From%202026-12-17%2020-53-32.png)

## Exécution du programme

### Compatibilité et prérequis

* Conçu et testé sous **Linux** (**Debian 13 / GNOME**). Non testé sous **macOS** ni **Windows** — une compatibilité avec macOS est envisageable avec sa base UNIX, mais reste à confirmer
* S'exécute en ligne de commande dans un **terminal**

### Lancement

Il suffit de cloner le dépôt GitHub, de se placer dans le dossier du projet, puis de lancer le jeu !

```bash
git clone https://github.com/marwantrc/snakemac.git
cd snakemac
./build/snake
```

## Organisation du code

L'architecture sépare les structures de données de la boucle principale :

* **Structures dédiées (`.hpp` / `.cpp`) :** chaque entité dispose de sa paire d'en-tête et d'implémentation, sauf la position qui n'utilise qu'un fichier `.hpp` :
  * `Snake` — gestion du serpent
  * `Food` — gestion de la nourriture
  * `Grid` — gestion du plateau de jeu
  * `Position` — coordonnées (`.hpp` uniquement)
* Les méthodes sont déclarées dans les fichiers `.hpp` puis définies dans les `.cpp` correspondants
* Le `main` regroupe l'initialisation, les fonctions de dessin, la gestion des entrées clavier ainsi que le pilotage de l'état du jeu via l'énumération `GameState`

## Améliorations par rapport au code de base

* Le jeu de base est intégralement implémenté, stable et jouable
* **Support optionnel des touches `ZQSD` :** ajout d'une option permettant d'activer ou de désactiver le déplacement via `ZQSD`.
* Le rendu par caractères de *box-drawing* pour le serpent et les murs élimine l'asymétrie visuelle entre largeur et hauteur liée aux caractères ASCII classiques, tout en supprimant les interlignes pour un affichage continu.
  * Affichage fonctionnel sur le terminal Linux et le terminal intégré de VS Code. Le rendu sur d'autres émulateurs de terminal ou systèmes d'exploitation reste à vérifier

## Problèmes rencontrés et choix d'implémentation

### Déplacement du serpent

Initialement, le déplacement était envisagé **de la tête vers la queue**, en récupérant la position d'un segment pour la transférer à celui qui le suit. Cette approche s'avère compliquée à réaliser car elle écrase immédiatement les coordonnées précédentes avant que les segments suivants ne puissent les lire ; il faudrait alors maintenir des copies ou des variables temporaires à chaque étape, ce qui alourdit la logique et augmente les risques d'erreurs.

À l'inverse, parcourir le serpent **de la queue vers la tête** permet à chaque segment de prendre naturellement la position occupée à l'image précédente par le segment juste devant lui, sans écraser de données utiles, avant de simplement faire avancer la tête selon la direction active.

### Réinitialisation des attributs du terminal

La réinitialisation des attributs du terminal (*restore_default_attributes*) est appelée de manière quasi-systématique dans la plupart des fonctions de dessin afin d'éviter tout artefact ou résidu de style lors du rafraîchissement des images, méthode qui je l'admets, relève quelque peu du *brute force*.

### Structuration et optimisation

L'objectif prioritaire ayant été d'obtenir un programme fonctionnel plutôt qu'un code parfaitement optimisé, l'organisation du `main` reste pragmatique : les fonctions y sont déclarées au fil de l'eau selon l'ordre nécessaire pour garantir l'existence des variables lors de leur appel.