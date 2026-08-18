# 🎲 Game Platform C

## 📖 Contexte

Projet réalisé dans le cadre de mon cursus en Bachelier Informatique (cours d'algorithmique/langage C). L'objectif était de concevoir, en C pur, une plateforme complète de gestion de jeux : inscription/connexion des membres, plusieurs mini-jeux, système d'avis et de notation, ainsi qu'un espace administrateur pour gérer les utilisateurs.

Le projet met l'accent sur la manipulation de structures de données, la gestion mémoire manuelle et la persistance des données via des fichiers binaires — sans base de données ni framework, uniquement la bibliothèque standard C.

## 🕹️ Fonctionnalités

* **Authentification** : inscription et connexion des membres via adresse email, avec validation des saisies (format email, absence de chiffres dans les noms, etc.)
* **4 mini-jeux** : Jeu de dé, Devinette, Roulette russe, Pile ou face — chacun avec un système de score
* **Avis \& notation** : chaque membre peut noter un jeu (/5) et laisser un commentaire, consultable par les autres utilisateurs
* **Espace administrateur** (accès protégé par code) :

  * Ajout, modification et suppression de membres
  * Recherche par prénom, nom ou score
  * Vue d'ensemble de tous les membres inscrits
* **Persistance des données** : sauvegarde/chargement automatique des membres, jeux et avis dans des fichiers binaires (`.dat`) entre chaque session

## 🧠 Concepts techniques mis en œuvre

* **Structures de données** : `struct membre`, `struct jeu`, `struct avis`
* **Allocation dynamique de mémoire** (`realloc`) pour la liste des avis, de taille variable
* **Algorithmes de tri** : tri à bulles (par email, par score)
* **Recherche dichotomique** sur les emails triés, pour vérifier l'unicité à l'inscription
* **Gestion de fichiers binaires** : lecture/écriture avec `fread`/`fwrite`, mise à jour via fichier temporaire
* **Modularité** : découpage strict du programme en fonctions à responsabilité unique (saisie, validation, affichage, recherche, tri, persistance...)

## 🛠️ Stack technique

* **Langage** : C (ANSI C, bibliothèque standard uniquement)
* **Compilateur** : GCC (ou tout compilateur C standard)
* **Stockage** : fichiers binaires (`membre.dat`, `jeu.dat`, `avis.dat`)

## 🚀 Installation \& Lancement

### Prérequis

* Un compilateur C (GCC recommandé)

### Compilation

```bash
gcc -o game\\\_platform main.c
```

### Lancement

```bash
./game\\\_platform
```

> 💡 Le projet a été développé avec \\\*\\\*Code::Blocks\\\*\\\* (IDE utilisant GCC/MinGW en arrière-plan). Tu peux aussi simplement ouvrir `main.c` dans Code::Blocks, créer un nouveau projet "Console Application (C)" et cliquer sur "Build and Run".

> ⚠️ Le programme cherche les fichiers `membre.dat` et `jeu.dat` au démarrage. S'ils n'existent pas encore, un message d'erreur s'affiche mais le programme reste utilisable (les membres pourront s'inscrire normalement).

### Accès administrateur

Le menu "Gestionnaire" est protégé par un code d'accès (voir dans le code source).

## 📋 Aperçu du menu principal

```
1) Jouer
2) Afficher les avis
3) Gestionnaire
4) FIN
```

## 👨‍💻 Développeur

Jeremy Muanza — Étudiant en Bachelier Informatique, orientation Développement d'Applications

\---

*Projet académique réalisé dans le cadre de mes études, à des fins d'apprentissage de l'algorithmique et du langage C.*



