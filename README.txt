Projet : Gestion des commandes d'un restaurant (listes chaînées simples)
Fichiers :
  - main.c        : menu interactif (19 options)
  - restaurant.h  : structures, constantes et prototypes
  - restaurant.c  : implémentation de toutes les fonctions
  - Analyse_Complexite.pdf : réponses à la Partie 4 (6.1 et 6.2)
  - Analyse_Complexite.docx : version modifiable du rapport

Compilation (MinGW / gcc) :
  gcc -std=c11 -Wall main.c restaurant.c -o restaurant.exe

Exécution :
  restaurant.exe

Langue :
  Au lancement, le programme demande obligatoirement de choisir :
    1 = Français, 2 = English, 3 = Español.
  Tous les menus, invites et messages s'adaptent ensuite exclusivement
  à la langue choisie.

Remarques :
  - Champ ordreArrivee auto-incrémenté à la création de chaque commande.
  - Division, fusion, déplacement et inversion manipulent directement les pointeurs.
  - Toute la mémoire allouée avec malloc() est libérée avec free() avant la sortie .
