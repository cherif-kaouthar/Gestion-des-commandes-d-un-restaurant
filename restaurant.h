

#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_NOM 100
#define CAPACITE_TABLE 4

/* Langue / Language / Idioma */
typedef enum {
    LANG_FR = 0,
    LANG_EN = 1,
    LANG_ES = 2
} Langue;

extern Langue g_lang;

/* Selection de la langue au demarrage */
void choisirLangue(void);

/* Retourne la chaine correspondant a la langue selectionnee */
const char* S(const char* fr, const char* en, const char* es);

/* Type de commande */
#define TYPE_SUR_PLACE 1
#define TYPE_A_EMPORTER 2

/* Etat de la commande */
#define ETAT_EN_ATTENTE    0
#define ETAT_EN_PREPARATION 1
#define ETAT_TERMINEE      2


/* Structure d'une commande (noeud de la liste chainee simple) */
typedef struct Commande {
    int id;                     /* Identifiant unique */
    char nomClient[MAX_NOM];    /* Nom du client */
    int numTable;               /* Numero de table (0 si a emporter) */
    int nbPersonnes;            /* Nombre de personnes (1 a 4), 0 si a emporter */
    int type;                   /* 1: Sur place, 2: A emporter */
    double montant;             /* Montant total en DA */
    int etat;                   /* 0: En attente, 1: En preparation, 2: Terminee */
    int ordreArrivee;           /* Ordre d'arrivee (auto-incremente) */
    struct Commande *suivant;   /* Pointeur vers le noeud suivant */
} Commande;

/* -------------------------------------------------------------------------- */
/*                        Utilitaires / Affichage                              */
/* -------------------------------------------------------------------------- */

int lireEntier(const char *message);
void lireChaine(char *buffer, int taille);
const char* typeVersChaine(int type);
int personnesSurTable(const Commande *tete, int numTable, int exclureId);
int tableDisponible(const Commande *tete, int numTable, int nbPersonnes, int exclureId);
const char* etatVersChaine(int etat);
void afficherCommande(const Commande *c);
void afficherListe(const Commande *tete);
Commande* creerCommande(int *prochainId, int *prochainOrdre);
Commande* saisirCommande(Commande *tete, int *prochainId, int *prochainOrdre);
int idExiste(const Commande *tete, int id);
int compterCommandes(const Commande *tete);
void libererListe(Commande **tete);

/* -------------------------------------------------------------------------- */
/*                   Partie 1 : Gestion des commandes                           */
/* -------------------------------------------------------------------------- */

/* 1. Creation d'une commande (allocation + saisie) */
/*    -> creerCommande / saisirCommande */

/* 2. Ajout d'une commande a la fin de la liste (respecte l'ordre d'arrivee) */
void ajouterCommandeFin(Commande **tete, Commande *nouvelle);

/* 3. Suppression d'une commande par identifiant (si non terminee) */
int supprimerCommande(Commande **tete, int id);

/* 4. Modification d'une commande existante */
int modifierCommande(Commande *tete, int id);

/* 5. Recherche d'une commande par identifiant ou nom du client */
Commande* rechercherParId(Commande *tete, int id);
Commande* rechercherParNom(Commande *tete, const char *nom);
void rechercherCommande(Commande *tete);

/* 6. Affichage des commandes (voir afficherListe) */

/* 7. Mise a jour de l'etat d'une commande */
int mettreAJourEtat(Commande *tete, int id);

/* 8. Calcul du montant total de toutes les commandes */
double calculerMontantTotal(const Commande *tete);

/* -------------------------------------------------------------------------- */
/*                   Partie 2 : Manipulations avancees                         */
/* -------------------------------------------------------------------------- */

/* 9. Insertion d'une commande a une position donnee */
int insererPosition(Commande **tete, Commande *nouvelle, int position, int *prochainOrdre);

/* 10. Creation de listes separees (sur place / a emporter) */
void separerSelonType(Commande *source, Commande **listeSurPlace, Commande **listeAEmporter);

/* 11. Division de la liste en deux a partir d'une position donnee */
void diviserListe(Commande **tete, int position, Commande **liste2);

/* 12. Fusion de deux listes organisees selon l'ordre d'arrivee */
Commande* fusionnerListes(Commande *l1, Commande *l2);

/* 13. Inversion de la liste (modification des pointeurs) */
void inverserListe(Commande **tete);

/* 14. Recherche de la k-ieme commande depuis la fin */
Commande* kiemeDepuisFin(Commande *tete, int k);

/* 15. Deplacement des commandes terminees vers une autre liste */
void deplacerCommandesTerminees(Commande **source, Commande **terminees);

/* 16. Recherche des clients communs entre deux listes */
void afficherClientsCommuns(Commande *l1, Commande *l2);

/* 17. Extraction des commandes d'un client (nouvelle liste) */
Commande* extraireCommandesClient(Commande *source, const char *nom);

/* -------------------------------------------------------------------------- */
/*                   Partie 3 : Statistiques et gestion                         */
/* -------------------------------------------------------------------------- */

/* 1. Nombre total de commandes */
int nombreTotalCommandes(const Commande *tete);

/* 2. Commande ayant le montant le plus eleve */
Commande* commandeMontantMax(Commande *tete);

/* 3. Montant moyen des commandes */
double montantMoyen(const Commande *tete);

/* 4. Client ayant passe le plus grand nombre de commandes */
void clientPlusFidele(const Commande *tete);

/* 5. Compter les commandes selon leur type */
void compterParType(const Commande *tete, int *nbSurPlace, int *nbAEmporter);

/* 6. Compter les commandes selon leur etat */
void compterParEtat(const Commande *tete, int *nbAttente, int *nbPreparation, int *nbTerminee);

/* 7. Montant total des commandes terminees */
double montantTotalTerminees(const Commande *tete);

/* 8. Nombre de commandes en attente */
int nombreCommandesEnAttente(const Commande *tete);

/* 9. Comparer deux listes selon leur montant total */
void comparerDeuxListes(const Commande *l1, const Commande *l2);

/* 10. Sauvegarder les commandes dans un fichier texte */
int sauvegarderCommandes(const Commande *tete, const char *nomFichier);

/* 11. Charger les commandes depuis un fichier */
Commande* chargerCommandes(const char *nomFichier, int *prochainId, int *prochainOrdre);

/* Affichage du menu des statistiques */
void afficherStatistiques(Commande *tete, Commande *liste2);

#endif /* RESTAURANT_H */
