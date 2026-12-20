/*
 * main.c
 * Menu interactif du projet : Gestion des commandes d'un restaurant
 *
 * Projet : Gestion des commandes d'un restaurant (Listes chaînées simples)
 * Réalisé par : CHERIF Kaouthar Khadidja - SBARGOUD Basma - NADJI Farah
 * Groupe : 6 | Année universitaire : 2026-2027
 */

#include "restaurant.h"

/* Prototypes des fonctions locales au menu */
static void afficherMenu(void);
static int lireChoixMenu(void);
static void pauseConsole(void);
static Commande* construireListeSecondService(int *prochainId, int *prochainOrdre);
static void menuSecondService(Commande **liste2, int *prochainId, int *prochainOrdre);

int main(void) {
    Commande *liste = NULL;
    Commande *liste2 = NULL;
    int prochainId = 1;
    int prochainOrdre = 1;
    int choix;
    int id;
    int position;
    int k;
    char nom[MAX_NOM];
    char nomFichier[256];

    Commande *surPlace = NULL;
    Commande *aEmporter = NULL;
    Commande *listeB = NULL;
    Commande *terminees = NULL;
    Commande *extraites = NULL;
    Commande *nouvelle = NULL;

    choisirLangue();
        printf("=============================================================================\n");

    do {
        afficherMenu();
        choix = lireChoixMenu();

        switch (choix) {
            /* 1. Ajouter une commande */
            case 1:
                nouvelle = saisirCommande(liste, &prochainId, &prochainOrdre);
                if (nouvelle != NULL) {
                    ajouterCommandeFin(&liste, nouvelle);
                    printf(S("[OK] Commande ajoutee a la fin de la liste (ordre d'arrivee respecte).\n", "[OK] Order added at the end of the list (arrival order respected).\n", "[OK] Pedido agregado al final de la lista (orden de llegada respetado).\n"));
                }
                break;

            /* 2. Supprimer une commande */
            case 2:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    id = lireEntier(S("Entrez l'ID de la commande a supprimer : ", "Enter order ID to delete: ", "Ingrese el ID del pedido a eliminar: "));
                    supprimerCommande(&liste, id);
                }
                break;

            /* 3. Modifier une commande */
            case 3:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    id = lireEntier(S("Entrez l'ID de la commande a modifier : ", "Enter order ID to modify: ", "Ingrese el ID del pedido a modificar: "));
                    modifierCommande(liste, id);
                }
                break;

            /* 4. Rechercher une commande */
            case 4:
                rechercherCommande(liste);
                break;

            /* 5. Afficher toutes les commandes */
            case 5:
                afficherListe(liste);
                break;

            /* 6. Modifier l'etat d'une commande */
            case 6:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    id = lireEntier(S("Entrez l'ID de la commande : ", "Enter order ID: ", "Ingrese el ID del pedido: "));
                    mettreAJourEtat(liste, id);
                }
                break;

            /* 7. Inserer une commande a une position donnee */
            case 7:
                position = lireEntier(S("Position d'insertion (1 = debut) : ", "Insertion position (1 = beginning): ", "Posicion de insercion (1 = inicio): "));
                nouvelle = saisirCommande(liste, &prochainId, &prochainOrdre);
                if (nouvelle != NULL) {
                    if (!insererPosition(&liste, nouvelle, position, &prochainOrdre)) {
                        free(nouvelle); /* l'insertion a echoue : on libere la cellule */
                        printf(S("[Info] Commande non inseree, memoire liberee.\n", "[Info] Order not inserted, memory freed.\n", "[Info] Pedido no insertado, memoria liberada.\n"));
                    }
                }
                break;

            /* 8. Separer les commandes selon leur type */
            case 8:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    separerSelonType(liste, &surPlace, &aEmporter);
                    printf(S("\n--- Liste des commandes SUR PLACE ---\n", "\n--- DINE-IN ORDERS LIST ---\n", "\n--- LISTA DE PEDIDOS EN EL LOCAL ---\n"));
                    afficherListe(surPlace);
                    printf(S("\n--- Liste des commandes A EMPORTER ---\n", "\n--- TAKEAWAY ORDERS LIST ---\n", "\n--- LISTA DE PEDIDOS PARA LLEVAR ---\n"));
                    afficherListe(aEmporter);
                    libererListe(&surPlace);
                    libererListe(&aEmporter);
                }
                break;

            /* 9. Diviser une liste de commandes */
            case 9:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    position = lireEntier(S("Position de division (la premiere liste contient les commandes avant cette position) : ", "Split position (first list contains orders before this position): ", "Posicion de division (la primera lista contiene los pedidos antes de esta posicion): "));
                    diviserListe(&liste, position, &listeB);
                    printf(S("\n--- Premiere liste ---\n", "\n--- First list ---\n", "\n--- Primera lista ---\n"));
                    afficherListe(liste);
                    printf(S("\n--- Deuxieme liste ---\n", "\n--- Second list ---\n", "\n--- Segunda lista ---\n"));
                    afficherListe(listeB);

                    /* On recompose la liste initiale pour ne pas perdre les commandes */
                    liste = fusionnerListes(liste, listeB);
                    listeB = NULL;
                    printf(S("[Info] Liste initiale recomposee apres demonstration.\n", "[Info] Original list restored after demonstration.\n", "[Info] Lista original recompuesta despues de la demostracion.\n"));
                }
                break;

            /* 10. Fusionner deux listes de commandes */
            case 10:
                menuSecondService(&liste2, &prochainId, &prochainOrdre);
                if (liste2 == NULL) {
                    printf(S("[Info] Liste du service 2 vide. Rien a fusionner.\n", "[Info] Service 2 list is empty. Nothing to merge.\n", "[Info] La lista del servicio 2 esta vacia. Nada que fusionar.\n"));
                } else {
                    printf(S("\n--- Liste du service 1 ---\n", "\n--- Service 1 list ---\n", "\n--- Lista del servicio 1 ---\n"));
                    afficherListe(liste);
                    printf(S("\n--- Liste du service 2 ---\n", "\n--- Service 2 list ---\n", "\n--- Lista del servicio 2 ---\n"));
                    afficherListe(liste2);
                    liste = fusionnerListes(liste, liste2);
                    liste2 = NULL;
                    printf(S("\n[OK] Fusion terminee. Resultat :\n", "\n[OK] Merge completed. Result:\n", "\n[OK] Fusion terminada. Resultado:\n"));
                    afficherListe(liste);
                }
                break;

            /* 11. Inverser une liste */
            case 11:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    inverserListe(&liste);
                    printf(S("[OK] Liste inversee :\n", "[OK] List reversed:\n", "[OK] Lista invertida:\n"));
                    afficherListe(liste);
                }
                break;

            /* 12. Rechercher la k-ieme commande depuis la fin */
            case 12:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    k = lireEntier(S("Entrez k (1 = derniere commande) : ", "Enter k (1 = last order): ", "Ingrese k (1 = ultimo pedido): "));
                    nouvelle = kiemeDepuisFin(liste, k);
                    if (nouvelle == NULL) {
                        printf(S("[Info] Commande introuvable pour k = %d.\n", "[Info] No order found for k = %d.\n", "[Info] Pedido no encontrado para k = %d.\n"), k);
                    } else {
                        printf(S("[OK] Commande n°%d depuis la fin :\n", "[OK] Order #%d from the end:\n", "[OK] Pedido n°%d desde el final:\n"), k);
                        afficherCommande(nouvelle);
                    }
                }
                break;

            /* 13. Deplacer les commandes terminees */
            case 13:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    deplacerCommandesTerminees(&liste, &terminees);
                    printf(S("\n--- Commandes restantes ---\n", "\n--- Remaining orders ---\n", "\n--- Pedidos restantes ---\n"));
                    afficherListe(liste);
                    printf(S("\n--- Commandes terminees ---\n", "\n--- Completed orders ---\n", "\n--- Pedidos terminados ---\n"));
                    afficherListe(terminees);
                    /* On replace les commandes terminees dans la liste principale */
                    liste = fusionnerListes(liste, terminees);
                    terminees = NULL;
                    printf(S("[Info] Liste principale recomposee apres demonstration.\n", "[Info] Main list restored after demonstration.\n", "[Info] Lista principal recompuesta despues de la demostracion.\n"));
                }
                break;

            /* 14. Rechercher les clients communs */
            case 14:
                menuSecondService(&liste2, &prochainId, &prochainOrdre);
                afficherClientsCommuns(liste, liste2);
                break;

            /* 15. Extraire les commandes d'un client */
            case 15:
                if (liste == NULL) {
                    printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
                } else {
                    printf(S("Nom du client a extraire : ", "Customer name to extract: ", "Nombre del cliente a extraer: "));
                    lireChaine(nom, MAX_NOM);
                    extraites = extraireCommandesClient(liste, nom);
                    printf(S("\n--- Commandes de \"%s\" ---\n", "\n--- Orders of \"%s\" ---\n", "\n--- Pedidos de \"%s\" ---\n"), nom);
                    afficherListe(extraites);
                    libererListe(&extraites);
                }
                break;

            /* 16. Afficher les statistiques */
            case 16:
                afficherStatistiques(liste, liste2);
                break;

            /* 17. Sauvegarder les donnees */
            case 17:
                printf(S("Nom du fichier de sauvegarde (ex: commandes.txt) : ", "Save file name (e.g. commandes.txt): ", "Nombre del archivo de guardado (ej: commandes.txt): "));
                lireChaine(nomFichier, sizeof(nomFichier));
                if (strlen(nomFichier) == 0) {
                    strcpy(nomFichier, "commandes.txt");
                }
                sauvegarderCommandes(liste, nomFichier);
                break;

            /* 18. Charger les donnees */
            case 18:
                printf(S("Nom du fichier a charger (ex: commandes.txt) : ", "File name to load (e.g. commandes.txt): ", "Nombre del archivo a cargar (ej: commandes.txt): "));
                lireChaine(nomFichier, sizeof(nomFichier));
                if (strlen(nomFichier) == 0) {
                    strcpy(nomFichier, "commandes.txt");
                }
                libererListe(&liste);
                liste = chargerCommandes(nomFichier, &prochainId, &prochainOrdre);
                break;

            /* 19. Quitter */
            case 19:
                printf(S("\nLiberation de la memoire et fermeture du programme...\n", "\nFreeing memory and closing the program...\n", "\nLiberando memoria y cerrando el programa...\n"));
                break;

            default:
                printf(S("[Erreur] Choix invalide. Veuillez choisir un numero de 1 a 19.\n", "[Error] Invalid choice. Please choose a number from 1 to 19.\n", "[Error] Opcion invalida. Por favor elija un numero de 1 a 19.\n"));
                break;
        }

        if (choix != 19) {
            pauseConsole();
        }

    } while (choix != 19);

    /* Liberation de toute la memoire avant de quitter */
    libererListe(&liste);
    libererListe(&liste2);
    libererListe(&surPlace);
    libererListe(&aEmporter);
    libererListe(&listeB);
    libererListe(&terminees);
    libererListe(&extraites);

    printf(S("[OK] Memoire liberee. Fin du programme. Bon travail !\n", "[OK] Memory freed. End of program. Good work!\n", "[OK] Memoria liberada. Fin del programa. Buen trabajo!\n"));
    return 0;
}

/* -------------------------------------------------------------------------- */
/*                       Fonctions locales au menu                             */
/* -------------------------------------------------------------------------- */

static void afficherMenu(void) {
    printf("\n");
    printf("=============================================================================\n");
    printf(S("  1.  Ajouter une commande\n", "  1.  Add an order\n", "  1.  Agregar un pedido\n"));
    printf(S("  2.  Supprimer une commande\n", "  2.  Delete an order\n", "  2.  Eliminar un pedido\n"));
    printf(S("  3.  Modifier une commande\n", "  3.  Modify an order\n", "  3.  Modificar un pedido\n"));
    printf(S("  4.  Rechercher une commande\n", "  4.  Search for an order\n", "  4.  Buscar un pedido\n"));
    printf(S("  5.  Afficher toutes les commandes\n", "  5.  Display all orders\n", "  5.  Mostrar todos los pedidos\n"));
    printf(S("  6.  Modifier l'etat d'une commande\n", "  6.  Update order status\n", "  6.  Actualizar estado de un pedido\n"));
    printf(S("  7.  Inserer une commande a une position donnee\n", "  7.  Insert an order at a given position\n", "  7.  Insertar un pedido en una posicion dada\n"));
    printf(S("  8.  Separer les commandes selon leur type\n", "  8.  Separate orders by type\n", "  8.  Separar pedidos por tipo\n"));
    printf(S("  9.  Diviser une liste de commandes\n", "  9.  Split an order list\n", "  9.  Dividir una lista de pedidos\n"));
    printf(S(" 10.  Fusionner deux listes de commandes\n", " 10.  Merge two order lists\n", " 10.  Fusionar dos listas de pedidos\n"));
    printf(S(" 11.  Inverser une liste\n", " 11.  Reverse a list\n", " 11.  Invertir una lista\n"));
    printf(S(" 12.  Rechercher la k-ieme commande depuis la fin\n", " 12.  Find the k-th order from the end\n", " 12.  Buscar el k-esimo pedido desde el final\n"));
    printf(S(" 13.  Deplacer les commandes terminees\n", " 13.  Move completed orders\n", " 13.  Mover pedidos terminados\n"));
    printf(S(" 14.  Rechercher les clients communs\n", " 14.  Find common customers\n", " 14.  Buscar clientes comunes\n"));
    printf(S(" 15.  Extraire les commandes d'un client\n", " 15.  Extract a customer's orders\n", " 15.  Extraer pedidos de un cliente\n"));
    printf(S(" 16.  Afficher les statistiques\n", " 16.  Display statistics\n", " 16.  Mostrar estadisticas\n"));
    printf(S(" 17.  Sauvegarder les donnees\n", " 17.  Save data\n", " 17.  Guardar datos\n"));
    printf(S(" 18.  Charger les donnees\n", " 18.  Load data\n", " 18.  Cargar datos\n"));
    printf(S(" 19.  Quitter\n", " 19.  Quit\n", " 19.  Salir\n"));
    printf("=============================================================================\n");
}

static int lireChoixMenu(void) {
    return lireEntier(S("Votre choix (1-19) : ", "Your choice (1-19): ", "Su eleccion (1-19): "));
}

static void pauseConsole(void) {
    char buf[8];
    printf(S("\nAppuyez sur Entree pour continuer...", "\nPress Enter to continue...", "\nPresione Enter para continuar..."));
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return;
    }
    /* si l'utilisateur a tape plus que la taille du buffer, vider le reste */
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

/* Construit une liste pour le second service (saisie manuelle) */
static Commande* construireListeSecondService(int *prochainId, int *prochainOrdre) {
    Commande *liste = NULL;
    int reponse;

    do {
        Commande *c = saisirCommande(liste, prochainId, prochainOrdre);
        if (c != NULL) {
            ajouterCommandeFin(&liste, c);
        }
        reponse = lireEntier(S("Ajouter une autre commande au service 2 ? (1=oui, 0=non) : ", "Add another order to service 2? (1=yes, 0=no): ", "Agregar otro pedido al servicio 2? (1=si, 0=no): "));
    } while (reponse == 1);

    return liste;
}

/* Sous-menu pour gerer la liste du service 2 */
static void menuSecondService(Commande **liste2, int *prochainId, int *prochainOrdre) {
    int choix;

    printf(S("\n--- GESTION DU SERVICE 2 ---\n", "\n--- SERVICE 2 MANAGEMENT ---\n", "\n--- GESTION DEL SERVICIO 2 ---\n"));
    printf(S("  1. Saisir une nouvelle liste de commandes\n", "  1. Enter a new list of orders\n", "  1. Ingresar una nueva lista de pedidos\n"));
    printf(S("  2. Charger une liste depuis un fichier\n", "  2. Load a list from a file\n", "  2. Cargar una lista desde un archivo\n"));
    printf(S("  3. Conserver la liste actuelle\n", "  3. Keep the current list\n", "  3. Conservar la lista actual\n"));
    choix = lireEntier("Votre choix : ");

    if (choix == 1) {
        libererListe(liste2);
        *liste2 = construireListeSecondService(prochainId, prochainOrdre);
    } else if (choix == 2) {
        char nomFichier[256];
        libererListe(liste2);
        printf(S("Nom du fichier a charger : ", "File name to load: ", "Nombre del archivo a cargar: "));
        lireChaine(nomFichier, sizeof(nomFichier));
        *liste2 = chargerCommandes(nomFichier, prochainId, prochainOrdre);
    } else if (choix == 3) {
        printf(S("Liste actuelle du service 2 conservee (%d commande(s)).\n", "Current service 2 list kept (%d order(s)).\n", "Lista actual del servicio 2 conservada (%d pedido(s)).\n"),
               compterCommandes(*liste2));
    } else {
        printf(S("[Erreur] Choix invalide. Liste actuelle conservee.\n", "[Error] Invalid choice. Current list kept.\n", "[Error] Opcion invalida. Lista actual conservada.\n"));
    }
}
