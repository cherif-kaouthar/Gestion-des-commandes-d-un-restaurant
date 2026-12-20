
#include "restaurant.h"

Langue g_lang = LANG_FR;

const char* S(const char* fr, const char* en, const char* es) {
    switch (g_lang) {
        case LANG_EN: return en;
        case LANG_ES: return es;
        case LANG_FR:
        default:      return fr;
    }
}

void choisirLangue(void) {
    char buffer[100];
    int choix = 0;
    printf("============================================================\n");
    printf("  Veuillez choisir votre langue / Choose your language / \n");
    printf("  Elija su idioma :\n");
    printf("    1. Francais / French / Frances\n");
    printf("    2. English  / Anglais / Ingles\n");
    printf("    3. Espanol  / Espagnol / Spanish\n");
    printf("============================================================\n");
    while (1) {
        printf("Votre choix / Your choice / Su eleccion (1-3) : ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            g_lang = LANG_FR;
            return;
        }
        if (sscanf(buffer, "%d", &choix) == 1 && choix >= 1 && choix <= 3) {
            if (choix == 1) g_lang = LANG_FR;
            else if (choix == 2) g_lang = LANG_EN;
            else g_lang = LANG_ES;
            break;
        }
        printf("Choix invalide / Invalid choice / Opcion invalida.\n");
    }
}

/* -------------------------------------------------------------------------- */
/*                        Utilitaires / Affichage                              */
/* -------------------------------------------------------------------------- */

const char* typeVersChaine(int type) {
    switch (type) {
        case TYPE_SUR_PLACE:  return S("Sur place", "Dine-in", "En el local");
        case TYPE_A_EMPORTER: return S("A emporter", "Takeaway", "Para llevar");
        default:              return S("Inconnu", "Unknown", "Desconocido");
    }
}

const char* etatVersChaine(int etat) {
    switch (etat) {
        case ETAT_EN_ATTENTE:     return S("En attente", "Pending", "En espera");
        case ETAT_EN_PREPARATION: return S("En preparation", "In preparation", "En preparacion");
        case ETAT_TERMINEE:       return S("Terminee", "Completed", "Terminada");
        default:                  return S("Inconnu", "Unknown", "Desconocido");
    }
}

void afficherCommande(const Commande *c) {
    if (c == NULL) {
        printf(S("Commande invalide (NULL).\n", "Invalid order (NULL).\n", "Pedido invalido (NULL).\n"));
        return;
    }
    printf("-------------------------------------------------------------------------------------------------\n");
    printf(S("ID: %-5d | Ordre: %-4d | Client: %-20s | Table: %-3d | Pers: %-2d | Type: %-10s\n",
             "ID: %-5d | Order: %-4d | Customer: %-18s | Table: %-3d | Ppl: %-2d | Type: %-10s\n",
             "ID: %-5d | Orden: %-4d | Cliente: %-19s | Mesa: %-3d | Pers: %-2d | Tipo: %-10s\n"),
           c->id, c->ordreArrivee, c->nomClient, c->numTable, c->nbPersonnes, typeVersChaine(c->type));
    printf(S("          Montant: %-10.2f DA | Etat: %s\n",
             "          Amount: %-11.2f DA | Status: %s\n",
             "          Monto: %-12.2f DA | Estado: %s\n"),
           c->montant, etatVersChaine(c->etat));
    printf("-------------------------------------------------------------------------------------------------\n");
}

void afficherListe(const Commande *tete) {
    const Commande *courant;
    int i = 1;

    if (tete == NULL) {
        printf(S("\n[Info] La liste des commandes est vide.\n", "\n[Info] The order list is empty.\n", "\n[Info] La lista de pedidos esta vacia.\n"));
        return;
    }

    printf(S("\n============================== LISTE DES COMMANDES ==============================\n", "\n============================== ORDER LIST ======================================\n", "\n============================== LISTA DE PEDIDOS ================================\n"));
    printf(S("%-4s %-5s %-6s %-18s %-10s %-6s %-5s %-12s %-15s\n",
             "%-4s %-5s %-6s %-18s %-10s %-6s %-5s %-12s %-15s\n",
             "%-4s %-5s %-6s %-18s %-10s %-6s %-5s %-12s %-15s\n"),
           "N", "ID",
           S("Ordre", "Order", "Orden"),
           S("Client", "Customer", "Cliente"),
           S("Type", "Type", "Tipo"),
           S("Table", "Table", "Mesa"),
           S("Pers", "Ppl", "Pers"),
           S("Montant(DA)", "Amount(DA)", "Monto(DA)"),
           S("Etat", "Status", "Estado"));
    printf("-------------------------------------------------------------------------------------------\n");

    courant = tete;
    while (courant != NULL) {
        printf("%-4d %-5d %-6d %-18s %-10s %-6d %-5d %-12.2f %-15s\n",
               i,
               courant->id,
               courant->ordreArrivee,
               courant->nomClient,
               (courant->type == TYPE_SUR_PLACE) ? S("Sur place","Dine-in","En el local") : S("A emporter","Takeaway","Para llevar"),
               courant->numTable,
               courant->nbPersonnes,
               courant->montant,
               etatVersChaine(courant->etat));
        courant = courant->suivant;
        i++;
    }
    printf("-------------------------------------------------------------------------------------------\n");
    printf(S("Total : %d commande(s)\n", "Total: %d order(s)\n", "Total: %d pedido(s)\n"), i - 1);
}

int idExiste(const Commande *tete, int id) {
    const Commande *courant = tete;
    while (courant != NULL) {
        if (courant->id == id) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

int compterCommandes(const Commande *tete) {
    int n = 0;
    const Commande *courant = tete;
    while (courant != NULL) {
        n++;
        courant = courant->suivant;
    }
    return n;
}

/* Nombre de personnes actuellement installees a une table (commandes non terminees). */
int personnesSurTable(const Commande *tete, int numTable, int exclureId) {
    int total = 0;
    const Commande *courant = tete;
    if (numTable <= 0) return 0;
    while (courant != NULL) {
        if (courant->numTable == numTable && courant->etat != ETAT_TERMINEE && courant->id != exclureId) {
            total += courant->nbPersonnes;
        }
        courant = courant->suivant;
    }
    return total;
}

/* Verifie si une table peut accueillir nbPersonnes supplementaires. */
int tableDisponible(const Commande *tete, int numTable, int nbPersonnes, int exclureId) {
    int occupe = personnesSurTable(tete, numTable, exclureId);
    return (occupe + nbPersonnes) <= CAPACITE_TABLE;
}

void libererListe(Commande **tete) {
    Commande *courant;
    Commande *tmp;

    if (tete == NULL) return;

    courant = *tete;
    while (courant != NULL) {
        tmp = courant;
        courant = courant->suivant;
        free(tmp);
    }
    *tete = NULL;
}

/* -------------------------------------------------------------------------- */
/*                       Saisie / Creation d'une commande                       */
/* -------------------------------------------------------------------------- */

void lireChaine(char *buffer, int taille) {
    if (fgets(buffer, taille, stdin) != NULL) {
        size_t len = strlen(buffer);
        while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
            buffer[len - 1] = '\0';
            len--;
        }
    } else {
        buffer[0] = '\0';
        clearerr(stdin);
    }
}

int lireEntier(const char *message) {
    char buffer[100];
    int valeur;
    char extra;
    while (1) {
        printf("%s", message);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            clearerr(stdin);
            return 0;
        }
        if (sscanf(buffer, "%d %c", &valeur, &extra) == 1) {
            return valeur;
        }
        printf(S("[Erreur] Entree invalide. Veuillez saisir un entier.\n", "[Error] Invalid input. Please enter an integer.\n", "[Error] Entrada invalida. Por favor ingrese un entero.\n"));
    }
}

static double lireDouble(const char *message) {
    char buffer[100];
    double valeur;
    char extra;
    while (1) {
        printf("%s", message);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            clearerr(stdin);
            return 0.0;
        }
        if (sscanf(buffer, "%lf %c", &valeur, &extra) == 1) {
            return valeur;
        }
        printf(S("[Erreur] Entree invalide. Veuillez saisir un nombre.\n", "[Error] Invalid input. Please enter a number.\n", "[Error] Entrada invalida. Por favor ingrese un numero.\n"));
    }
}

Commande* creerCommande(int *prochainId, int *prochainOrdre) {
    Commande *c = (Commande *)malloc(sizeof(Commande));
    if (c == NULL) {
        printf(S("[Erreur] Allocation memoire echouee.\n", "[Error] Memory allocation failed.\n", "[Error] Fallo de asignacion de memoria.\n"));
        return NULL;
    }
    c->id = 0;
    c->nomClient[0] = '\0';
    c->numTable = 0;
    c->nbPersonnes = 0;
    c->type = TYPE_SUR_PLACE;
    c->montant = 0.0;
    c->etat = ETAT_EN_ATTENTE;
    c->ordreArrivee = 0;
    c->suivant = NULL;
    (void)prochainId;
    (void)prochainOrdre;
    return c;
}

Commande* saisirCommande(Commande *tete, int *prochainId, int *prochainOrdre) {
    Commande *c;
    int type;
    int table;
    int nbPersonnes;
    double montant;

    c = (Commande *)malloc(sizeof(Commande));
    if (c == NULL) {
        printf(S("[Erreur] Allocation memoire echouee.\n", "[Error] Memory allocation failed.\n", "[Error] Fallo de asignacion de memoria.\n"));
        return NULL;
    }

    c->id = (*prochainId);
    (*prochainId)++;
    c->ordreArrivee = (*prochainOrdre);
    (*prochainOrdre)++;
    c->suivant = NULL;
    c->nbPersonnes = 0;

    printf(S("\n--- Saisie de la commande (ID attribue: %d, Ordre: %d) ---\n", "\n--- Order entry (Assigned ID: %d, Order: %d) ---\n", "\n--- Entrada del pedido (ID asignado: %d, Orden: %d) ---\n"), c->id, c->ordreArrivee);

    printf(S("Nom du client : ", "Customer name: ", "Nombre del cliente: "));
    lireChaine(c->nomClient, MAX_NOM);
    while (strlen(c->nomClient) == 0) {
        printf(S("[Erreur] Le nom du client ne peut pas etre vide.\nNom du client : ", "[Error] Customer name cannot be empty.\nCustomer name: ", "[Error] El nombre del cliente no puede estar vacio.\nNombre del cliente: "));
        lireChaine(c->nomClient, MAX_NOM);
    }

    do {
        type = lireEntier(S("Type de commande (1 = Sur place, 2 = A emporter) : ", "Order type (1 = Dine-in, 2 = Takeaway): ", "Tipo de pedido (1 = En el local, 2 = Para llevar): "));
        if (type != TYPE_SUR_PLACE && type != TYPE_A_EMPORTER) {
            printf(S("[Erreur] Type invalide. Veuillez saisir 1 ou 2.\n", "[Error] Invalid type. Please enter 1 or 2.\n", "[Error] Tipo invalido. Por favor ingrese 1 o 2.\n"));
        }
    } while (type != TYPE_SUR_PLACE && type != TYPE_A_EMPORTER);
    c->type = type;

    if (c->type == TYPE_A_EMPORTER) {
        c->numTable = 0;
        c->nbPersonnes = 0;
        printf(S("Numero de table fixe a 0 (commande a emporter).\n", "Table number set to 0 (takeaway order).\n", "Numero de mesa fijado en 0 (pedido para llevar).\n"));
    } else {
        do {
            nbPersonnes = lireEntier(S("Nombre de personnes (1-4) : ", "Number of people (1-4): ", "Numero de personas (1-4): "));
            if (nbPersonnes < 1 || nbPersonnes > CAPACITE_TABLE) {
                printf(S("[Erreur] Le nombre de personnes doit etre entre 1 et 4.\n", "[Error] Number of people must be between 1 and 4.\n", "[Error] El numero de personas debe estar entre 1 y 4.\n"));
            }
        } while (nbPersonnes < 1 || nbPersonnes > CAPACITE_TABLE);
        c->nbPersonnes = nbPersonnes;

        while (1) {
            int occupe;
            int placesRestantes;
            table = lireEntier(S("Numero de table (entier > 0) : ", "Table number (integer > 0): ", "Numero de mesa (entero > 0): "));
            if (table <= 0) {
                printf(S("[Erreur] Le numero de table doit etre un entier positif.\n", "[Error] Table number must be a positive integer.\n", "[Error] El numero de mesa debe ser un entero positivo.\n"));
                continue;
            }
            occupe = personnesSurTable(tete, table, -1);
            placesRestantes = CAPACITE_TABLE - occupe;
            if (occupe + nbPersonnes > CAPACITE_TABLE) {
                printf(S("Table %d : places restantes = %d. Choisissez une autre table.\n",
                         "Table %d: remaining seats = %d. Choose another table.\n",
                         "Mesa %d: lugares restantes = %d. Elija otra mesa.\n"),
                       table, (placesRestantes < 0 ? 0 : placesRestantes));
                continue;
            }
            c->numTable = table;
            printf(S("Table %d : places restantes = %d\n",
                     "Table %d: remaining seats = %d\n",
                     "Mesa %d: lugares restantes = %d\n"),
                   table, CAPACITE_TABLE - (occupe + nbPersonnes));
            break;
        }
    }

    do {
        montant = lireDouble(S("Montant total (DA, > 0) : ", "Total amount (DA, > 0): ", "Monto total (DA, > 0): "));
        if (montant <= 0) {
            printf(S("[Erreur] Le montant doit etre un reel positif.\n", "[Error] Amount must be a positive number.\n", "[Error] El monto debe ser un numero positivo.\n"));
        }
    } while (montant <= 0);
    c->montant = montant;

    c->etat = ETAT_EN_ATTENTE;
    printf(S("Etat initial : En attente.\n", "Initial status: Pending.\n", "Estado inicial: En espera.\n"));

    return c;
}

/* -------------------------------------------------------------------------- */
/*                   Partie 1 : Gestion des commandes                           */
/* -------------------------------------------------------------------------- */

/* 2. Ajout d'une commande a la fin de la liste */
void ajouterCommandeFin(Commande **tete, Commande *nouvelle) {
    Commande *courant;

    if (nouvelle == NULL || tete == NULL) return;
    nouvelle->suivant = NULL;

    if (*tete == NULL) {
        *tete = nouvelle;
        return;
    }

    courant = *tete;
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouvelle;
}

/* 3. Suppression d'une commande par identifiant (si non terminee) */
int supprimerCommande(Commande **tete, int id) {
    Commande *courant;
    Commande *precedent;

    if (tete == NULL || *tete == NULL) {
        printf(S("[Erreur] La liste est vide. Suppression impossible.\n", "[Error] The list is empty. Cannot delete.\n", "[Error] La lista esta vacia. No se puede eliminar.\n"));
        return 0;
    }

    courant = *tete;
    precedent = NULL;

    while (courant != NULL && courant->id != id) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf(S("[Erreur] Aucune commande avec l'ID %d n'a ete trouvee.\n", "[Error] No order with ID %d was found.\n", "[Error] No se encontro ningun pedido con ID %d.\n"), id);
        return 0;
    }

    if (courant->etat == ETAT_TERMINEE) {
        printf(S("[Erreur] La commande %d est deja terminee. Suppression refusee.\n", "[Error] Order %d is already completed. Deletion refused.\n", "[Error] El pedido %d ya esta terminado. Eliminacion rechazada.\n"), id);
        return 0;
    }

    if (precedent == NULL) {
        *tete = courant->suivant;
    } else {
        precedent->suivant = courant->suivant;
    }

    free(courant);
    printf(S("[OK] Commande %d supprimee avec succes.\n", "[OK] Order %d deleted successfully.\n", "[OK] Pedido %d eliminado con exito.\n"), id);
    return 1;
}

/* 4. Modification d'une commande existante */
int modifierCommande(Commande *tete, int id) {
    Commande *c = rechercherParId(tete, id);
    int choix;
    int type;
    int table;
    int nbPersonnes;
    double montant;
    char buffer[MAX_NOM];

    if (c == NULL) {
        printf(S("[Erreur] Commande ID %d introuvable.\n", "[Error] Order ID %d not found.\n", "[Error] Pedido ID %d no encontrado.\n"), id);
        return 0;
    }

    printf(S("\nCommande trouvee :\n", "\nOrder found:\n", "\nPedido encontrado:\n"));
    afficherCommande(c);

    printf(S("\nQue souhaitez-vous modifier ?\n", "\nWhat do you want to modify?\n", "\nQue desea modificar?\n"));
    printf(S("  1. Nom du client\n", "  1. Customer name\n", "  1. Nombre del cliente\n"));
    printf(S("  2. Numero de table\n", "  2. Table number\n", "  2. Numero de mesa\n"));
    printf(S("  3. Type de commande\n", "  3. Order type\n", "  3. Tipo de pedido\n"));
    printf(S("  4. Montant\n", "  4. Amount\n", "  4. Monto\n"));
    printf(S("  5. Nombre de personnes\n", "  5. Number of people\n", "  5. Numero de personas\n"));
    printf(S("  6. Tout modifier\n", "  6. Modify all\n", "  6. Modificar todo\n"));
    printf(S("  0. Annuler\n", "  0. Cancel\n", "  0. Cancelar\n"));
    choix = lireEntier(S("Votre choix : ", "Your choice: ", "Su eleccion: "));

    if (choix == 0) {
        printf(S("Modification annulee.\n", "Modification cancelled.\n", "Modificacion cancelada.\n"));
        return 0;
    }
    if (choix < 0 || choix > 6) {
        printf(S("[Erreur] Choix invalide.\n", "[Error] Invalid choice.\n", "[Error] Opcion invalida.\n"));
        return 0;
    }

    if (choix == 1 || choix == 6) {
        printf(S("Nouveau nom du client : ", "New customer name: ", "Nuevo nombre del cliente: "));
        lireChaine(buffer, MAX_NOM);
        while (strlen(buffer) == 0) {
            printf(S("[Erreur] Nom vide. Nouveau nom : ", "[Error] Empty name. New name: ", "[Error] Nombre vacio. Nuevo nombre: "));
            lireChaine(buffer, MAX_NOM);
        }
        strncpy(c->nomClient, buffer, MAX_NOM - 1);
        c->nomClient[MAX_NOM - 1] = '\0';
    }

    if (choix == 3 || choix == 6) {
        do {
            type = lireEntier(S("Nouveau type (1 = Sur place, 2 = A emporter) : ", "New type (1 = Dine-in, 2 = Takeaway): ", "Nuevo tipo (1 = En el local, 2 = Para llevar): "));
            if (type != TYPE_SUR_PLACE && type != TYPE_A_EMPORTER) {
                printf(S("[Erreur] Type invalide.\n", "[Error] Invalid type.\n", "[Error] Tipo invalido.\n"));
            }
        } while (type != TYPE_SUR_PLACE && type != TYPE_A_EMPORTER);
        c->type = type;
        if (c->type == TYPE_A_EMPORTER) {
            c->numTable = 0;
            c->nbPersonnes = 0;
            printf(S("Numero de table fixe a 0 (a emporter).\n", "Table number set to 0 (takeaway).\n", "Numero de mesa puesto a 0 (para llevar).\n"));
        } else {
            /* si on passe en sur place, on demande aussi le nombre de personnes et la table */
            if (choix == 3) {
                do {
                    nbPersonnes = lireEntier(S("Nombre de personnes (1-4) : ", "Number of people (1-4): ", "Numero de personas (1-4): "));
                    if (nbPersonnes < 1 || nbPersonnes > CAPACITE_TABLE) {
                        printf(S("[Erreur] Le nombre de personnes doit etre entre 1 et 4.\n", "[Error] Number of people must be between 1 and 4.\n", "[Error] El numero de personas debe estar entre 1 y 4.\n"));
                    }
                } while (nbPersonnes < 1 || nbPersonnes > CAPACITE_TABLE);
                c->nbPersonnes = nbPersonnes;

                while (1) {
                    int occupe;
                    int placesRestantes;
                    table = lireEntier(S("Numero de table (entier > 0) : ", "Table number (integer > 0): ", "Numero de mesa (entero > 0): "));
                    if (table <= 0) {
                        printf(S("[Erreur] Numero de table invalide.\n", "[Error] Invalid table number.\n", "[Error] Numero de mesa invalido.\n"));
                        continue;
                    }
                    occupe = personnesSurTable(tete, table, c->id);
                    placesRestantes = CAPACITE_TABLE - occupe;
                    if (occupe + c->nbPersonnes > CAPACITE_TABLE) {
                        printf(S("Table %d : places restantes = %d. Choisissez une autre table.\n",
                                 "Table %d: remaining seats = %d. Choose another table.\n",
                                 "Mesa %d: lugares restantes = %d. Elija otra mesa.\n"),
                               table, (placesRestantes < 0 ? 0 : placesRestantes));
                        continue;
                    }
                    c->numTable = table;
                    printf(S("Table %d : places restantes = %d\n",
                             "Table %d: remaining seats = %d\n",
                             "Mesa %d: lugares restantes = %d\n"),
                           table, CAPACITE_TABLE - (occupe + c->nbPersonnes));
                    break;
                }
            }
        }
    }

    if (choix == 5 || choix == 6) {
        if (c->type == TYPE_A_EMPORTER) {
            c->nbPersonnes = 0;
        } else {
            do {
                nbPersonnes = lireEntier(S("Nouveau nombre de personnes (1-4) : ", "New number of people (1-4): ", "Nuevo numero de personas (1-4): "));
                if (nbPersonnes < 1 || nbPersonnes > CAPACITE_TABLE) {
                    printf(S("[Erreur] Le nombre de personnes doit etre entre 1 et 4.\n", "[Error] Number of people must be between 1 and 4.\n", "[Error] El numero de personas debe estar entre 1 y 4.\n"));
                }
            } while (nbPersonnes < 1 || nbPersonnes > CAPACITE_TABLE);
            c->nbPersonnes = nbPersonnes;
        }
    }

    if (choix == 2 || choix == 6) {
        if (c->type == TYPE_A_EMPORTER) {
            printf(S("[Info] Commande a emporter : numero de table reste 0.\n", "[Info] Takeaway order: table number remains 0.\n", "[Info] Pedido para llevar: el numero de mesa sigue siendo 0.\n"));
            c->numTable = 0;
        } else {
            while (1) {
                int occupe;
                int placesRestantes;
                table = lireEntier(S("Nouveau numero de table (> 0) : ", "New table number (> 0): ", "Nuevo numero de mesa (> 0): "));
                if (table <= 0) {
                    printf(S("[Erreur] Numero de table invalide.\n", "[Error] Invalid table number.\n", "[Error] Numero de mesa invalido.\n"));
                    continue;
                }
                occupe = personnesSurTable(tete, table, c->id);
                placesRestantes = CAPACITE_TABLE - occupe;
                if (occupe + c->nbPersonnes > CAPACITE_TABLE) {
                    printf(S("Table %d : places restantes = %d. Choisissez une autre table.\n",
                             "Table %d: remaining seats = %d. Choose another table.\n",
                             "Mesa %d: lugares restantes = %d. Elija otra mesa.\n"),
                           table, (placesRestantes < 0 ? 0 : placesRestantes));
                    continue;
                }
                c->numTable = table;
                printf(S("Table %d : places restantes = %d\n",
                         "Table %d: remaining seats = %d\n",
                         "Mesa %d: lugares restantes = %d\n"),
                       table, CAPACITE_TABLE - (occupe + c->nbPersonnes));
                break;
            }
        }
    }

    /* Si on a seulement change le nombre de personnes, on verifie la table actuelle */
    if (choix == 5 && c->type == TYPE_SUR_PLACE) {
        if (!tableDisponible(tete, c->numTable, c->nbPersonnes, c->id)) {
            int occupe = personnesSurTable(tete, c->numTable, c->id);
            int placesRestantes = CAPACITE_TABLE - occupe;
            printf(S("Table %d : places restantes = %d. Choisissez une autre table.\n",
                     "Table %d: remaining seats = %d. Choose another table.\n",
                     "Mesa %d: lugares restantes = %d. Elija otra mesa.\n"),
                   c->numTable, (placesRestantes < 0 ? 0 : placesRestantes));
            while (1) {
                table = lireEntier(S("Nouveau numero de table (> 0) : ", "New table number (> 0): ", "Nuevo numero de mesa (> 0): "));
                if (table <= 0) continue;
                occupe = personnesSurTable(tete, table, c->id);
                placesRestantes = CAPACITE_TABLE - occupe;
                if (occupe + c->nbPersonnes > CAPACITE_TABLE) {
                    printf(S("Table %d : places restantes = %d. Choisissez une autre table.\n",
                             "Table %d: remaining seats = %d. Choose another table.\n",
                             "Mesa %d: lugares restantes = %d. Elija otra mesa.\n"),
                           table, (placesRestantes < 0 ? 0 : placesRestantes));
                    continue;
                }
                c->numTable = table;
                printf(S("Table %d : places restantes = %d\n",
                         "Table %d: remaining seats = %d\n",
                         "Mesa %d: lugares restantes = %d\n"),
                       table, CAPACITE_TABLE - (occupe + c->nbPersonnes));
                break;
            }
        } else {
            int occupe = personnesSurTable(tete, c->numTable, c->id);
            printf(S("Table %d : places restantes = %d\n",
                     "Table %d: remaining seats = %d\n",
                     "Mesa %d: lugares restantes = %d\n"),
                   c->numTable, CAPACITE_TABLE - (occupe + c->nbPersonnes));
        }
    }

    if (choix == 4 || choix == 6) {
        do {
            montant = lireDouble(S("Nouveau montant (DA, > 0) : ", "New amount (DA, > 0): ", "Nuevo monto (DA, > 0): "));
            if (montant <= 0) printf(S("[Erreur] Montant invalide.\n", "[Error] Invalid amount.\n", "[Error] Monto invalido.\n"));
        } while (montant <= 0);
        c->montant = montant;
    }

    printf(S("[OK] Commande %d modifiee avec succes.\n", "[OK] Order %d modified successfully.\n", "[OK] Pedido %d modificado con exito.\n"), id);
    return 1;
}


/* 5. Recherche d'une commande */
Commande* rechercherParId(Commande *tete, int id) {
    Commande *courant = tete;
    while (courant != NULL) {
        if (courant->id == id) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

Commande* rechercherParNom(Commande *tete, const char *nom) {
    Commande *courant = tete;
    while (courant != NULL) {
        if (strcmp(courant->nomClient, nom) == 0) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

void rechercherCommande(Commande *tete) {
    int choix;
    int id;
    char nom[MAX_NOM];
    Commande *c;
    Commande *courant;
    int trouve;

    if (tete == NULL) {
        printf(S("[Info] La liste est vide.\n", "[Info] The list is empty.\n", "[Info] La lista esta vacia.\n"));
        return;
    }

    printf(S("\nRechercher par :\n", "\nSearch by:\n", "\nBuscar por:\n"));
    printf(S("  1. Identifiant\n", "  1. ID\n", "  1. Identificador\n"));
    printf(S("  2. Nom du client\n", "  2. Customer name\n", "  2. Nombre del cliente\n"));
    choix = lireEntier(S("Votre choix : ", "Your choice: ", "Su eleccion: "));

    if (choix == 1) {
        id = lireEntier(S("Entrez l'ID de la commande : ", "Enter order ID: ", "Ingrese el ID del pedido: "));
        c = rechercherParId(tete, id);
        if (c == NULL) {
            printf(S("[Info] Aucune commande trouvee avec l'ID %d.\n", "[Info] No order found with ID %d.\n", "[Info] No se encontro pedido con ID %d.\n"), id);
        } else {
            printf(S("[OK] Commande trouvee :\n", "[OK] Order found:\n", "[OK] Pedido encontrado:\n"));
            afficherCommande(c);
        }
    } else if (choix == 2) {
        printf(S("Entrez le nom du client : ", "Enter customer name: ", "Ingrese el nombre del cliente: "));
        lireChaine(nom, MAX_NOM);
        trouve = 0;
        courant = tete;
        printf(S("\nResultats de la recherche pour \"%s\" :\n", "\nSearch results for \"%s\":\n", "\nResultados de busqueda para \"%s\":\n"), nom);
        while (courant != NULL) {
            if (strcmp(courant->nomClient, nom) == 0) {
                afficherCommande(courant);
                trouve = 1;
            }
            courant = courant->suivant;
        }
        if (!trouve) {
            printf(S("[Info] Aucune commande trouvee pour le client \"%s\".\n", "[Info] No order found for customer \"%s\".\n", "[Info] No se encontro pedido para el cliente \"%s\".\n"), nom);
        }
    } else {
        printf(S("[Erreur] Choix invalide.\n", "[Error] Invalid choice.\n", "[Error] Opcion invalida.\n"));
    }
}

/* 7. Mise a jour de l'etat d'une commande */
int mettreAJourEtat(Commande *tete, int id) {
    Commande *c = rechercherParId(tete, id);
    int nouvelEtat;

    if (c == NULL) {
        printf(S("[Erreur] Commande ID %d introuvable.\n", "[Error] Order ID %d not found.\n", "[Error] Pedido ID %d no encontrado.\n"), id);
        return 0;
    }

    printf(S("Commande actuelle :\n", "Current order:\n", "Pedido actual:\n"));
    afficherCommande(c);
    printf(S("Etats possibles : 0 = En attente, 1 = En preparation, 2 = Terminee\n", "Possible statuses: 0 = Pending, 1 = In preparation, 2 = Completed\n", "Estados posibles: 0 = En espera, 1 = En preparacion, 2 = Terminada\n"));
    nouvelEtat = lireEntier(S("Nouvel etat : ", "New status: ", "Nuevo estado: "));

    if (nouvelEtat < 0 || nouvelEtat > 2) {
        printf(S("[Erreur] Etat invalide.\n", "[Error] Invalid status.\n", "[Error] Estado invalido.\n"));
        return 0;
    }

    if (c->etat == ETAT_TERMINEE && nouvelEtat != ETAT_TERMINEE) {
        printf(S("[Info] Attention : vous modifiez une commande deja terminee.\n", "[Info] Warning: you are modifying an already completed order.\n", "[Info] Atencion: esta modificando un pedido ya terminado.\n"));
    }
    if (nouvelEtat == c->etat) {
        printf(S("[Info] La commande est deja dans cet etat.\n", "[Info] The order is already in this status.\n", "[Info] El pedido ya esta en este estado.\n"));
        return 1;
    }

    c->etat = nouvelEtat;
    printf(S("[OK] Etat de la commande %d mis a jour : %s.\n", "[OK] Order %d status updated: %s.\n", "[OK] Estado del pedido %d actualizado: %s.\n"), id, etatVersChaine(c->etat));
    return 1;
}

/* 8. Calcul du montant total */
double calculerMontantTotal(const Commande *tete) {
    double total = 0.0;
    const Commande *courant = tete;
    while (courant != NULL) {
        total += courant->montant;
        courant = courant->suivant;
    }
    return total;
}
/* -------------------------------------------------------------------------- */
/*                   Partie 2 : Manipulations avancees                         */
/* -------------------------------------------------------------------------- */

/* 9. Insertion d'une commande a une position donnee (1 = tete) */
int insererPosition(Commande **tete, Commande *nouvelle, int position, int *prochainOrdre) {
    Commande *courant;
    Commande *precedent;
    int i;

    if (nouvelle == NULL || tete == NULL) return 0;

    if (position < 1) {
        printf(S("[Erreur] Position invalide (doit etre >= 1).\n", "[Error] Invalid position (must be >= 1).\n", "[Error] Posicion invalida (debe ser >= 1).\n"));
        return 0;
    }

    if (idExiste(*tete, nouvelle->id)) {
        printf(S("[Erreur] L'identifiant %d existe deja dans la liste.\n", "[Error] ID %d already exists in the list.\n", "[Error] El ID %d ya existe en la lista.\n"), nouvelle->id);
        return 0;
    }

    /* On reattribue l'ordre d'arrivee pour maintenir la chronologie apres insertion */
    if (prochainOrdre != NULL) {
        courant = *tete;
        while (courant != NULL) {
            if (courant->ordreArrivee >= *prochainOrdre) {
                *prochainOrdre = courant->ordreArrivee + 1;
            }
            courant = courant->suivant;
        }
        nouvelle->ordreArrivee = (*prochainOrdre)++;
    }

    if (position == 1) {
        nouvelle->suivant = *tete;
        *tete = nouvelle;
        printf(S("[OK] Commande inseree en tete de liste.\n", "[OK] Order inserted at the head of the list.\n", "[OK] Pedido insertado al inicio de la lista.\n"));
        return 1;
    }

    courant = *tete;
    precedent = NULL;
    i = 1;
    while (courant != NULL && i < position) {
        precedent = courant;
        courant = courant->suivant;
        i++;
    }

    if (courant == NULL && i < position) {
        printf(S("[Erreur] Position %d depasse la taille de la liste (%d commande(s)).\n", "[Error] Position %d exceeds list size (%d order(s)).\n", "[Error] La posicion %d excede el tamano de la lista (%d pedido(s)).\n"),
               position, compterCommandes(*tete));
        return 0;
    }

    nouvelle->suivant = courant;
    precedent->suivant = nouvelle;
    printf(S("[OK] Commande inseree a la position %d.\n", "[OK] Order inserted at position %d.\n", "[OK] Pedido insertado en la posicion %d.\n"), position);
    return 1;
}

/* 10. Creation de listes separees selon le type (nouvelles cellules) */
void separerSelonType(Commande *source, Commande **listeSurPlace, Commande **listeAEmporter) {
    const Commande *courant = source;
    Commande **queueSurPlace;
    Commande **queueAEmporter;

    if (listeSurPlace == NULL || listeAEmporter == NULL) return;

    *listeSurPlace = NULL;
    *listeAEmporter = NULL;
    queueSurPlace = listeSurPlace;
    queueAEmporter = listeAEmporter;

    while (courant != NULL) {
        Commande *copie = (Commande *)malloc(sizeof(Commande));
        if (copie == NULL) {
            printf(S("[Erreur] Allocation memoire echouee lors de la separation.\n", "[Error] Memory allocation failed during separation.\n", "[Error] Fallo de asignacion de memoria durante la separacion.\n"));
            break;
        }
        *copie = *courant;
        copie->suivant = NULL;

        if (copie->type == TYPE_SUR_PLACE) {
            *queueSurPlace = copie;
            queueSurPlace = &(copie->suivant);
        } else {
            *queueAEmporter = copie;
            queueAEmporter = &(copie->suivant);
        }
        courant = courant->suivant;
    }
}

/* 11. Division de la liste en deux a partir d'une position donnee */
void diviserListe(Commande **tete, int position, Commande **liste2) {
    Commande *courant;
    Commande *precedent;
    int i;

    if (tete == NULL || liste2 == NULL) return;

    if (position < 1) {
        printf(S("[Erreur] Position invalide.\n", "[Error] Invalid position.\n", "[Error] Posicion invalida.\n"));
        *liste2 = NULL;
        return;
    }

    if (*tete == NULL) {
        printf(S("[Info] Liste vide : aucune division possible.\n", "[Info] Empty list: no split possible.\n", "[Info] Lista vacia: no es posible dividir.\n"));
        *liste2 = NULL;
        return;
    }

    courant = *tete;
    precedent = NULL;
    i = 1;
    while (courant != NULL && i < position) {
        precedent = courant;
        courant = courant->suivant;
        i++;
    }

    if (courant == NULL) {
        printf(S("[Erreur] Position %d depasse la taille de la liste. Division impossible.\n", "[Error] Position %d exceeds list size. Split impossible.\n", "[Error] La posicion %d excede el tamano de la lista. Division imposible.\n"), position);
        *liste2 = NULL;
        return;
    }

    if (precedent == NULL) {
        *tete = NULL;
    } else {
        precedent->suivant = NULL;
    }
    *liste2 = courant;
    printf(S("[OK] Liste divisee : %d commande(s) avant la position %d.\n", "[OK] List split: %d order(s) before position %d.\n", "[OK] Lista dividida: %d pedido(s) antes de la posicion %d.\n"), i - 1, position);
}

/* 12. Fusion de deux listes triees selon ordreArrivee (reutilisation des cellules) */
Commande* fusionnerListes(Commande *l1, Commande *l2) {
    Commande *tete = NULL;
    Commande *queue = NULL;
    Commande *a = l1;
    Commande *b = l2;
    Commande *choisi;

    while (a != NULL && b != NULL) {
        if (a->ordreArrivee <= b->ordreArrivee) {
            choisi = a;
            a = a->suivant;
        } else {
            choisi = b;
            b = b->suivant;
        }
        choisi->suivant = NULL;
        if (tete == NULL) {
            tete = choisi;
            queue = choisi;
        } else {
            queue->suivant = choisi;
            queue = choisi;
        }
    }

    while (a != NULL) {
        choisi = a;
        a = a->suivant;
        choisi->suivant = NULL;
        if (tete == NULL) { tete = choisi; queue = choisi; }
        else { queue->suivant = choisi; queue = choisi; }
    }

    while (b != NULL) {
        choisi = b;
        b = b->suivant;
        choisi->suivant = NULL;
        if (tete == NULL) { tete = choisi; queue = choisi; }
        else { queue->suivant = choisi; queue = choisi; }
    }

    return tete;
}

/* 13. Inversion de la liste (modification directe des pointeurs) */
void inverserListe(Commande **tete) {
    Commande *precedent = NULL;
    Commande *courant;
    Commande *suivant;

    if (tete == NULL) return;

    courant = *tete;
    while (courant != NULL) {
        suivant = courant->suivant;
        courant->suivant = precedent;
        precedent = courant;
        courant = suivant;
    }
    *tete = precedent;
}

/* 14. Recherche de la k-ieme commande depuis la fin (sans inversion, sans tableau) */
Commande* kiemeDepuisFin(Commande *tete, int k) {
    Commande *rapide;
    Commande *lent;
    int i;

    if (tete == NULL || k < 1) return NULL;

    rapide = tete;
    for (i = 1; i < k; i++) {
        if (rapide == NULL) {
            printf(S("[Erreur] k (%d) depasse le nombre de commandes de la liste.\n", "[Error] k (%d) exceeds the number of orders in the list.\n", "[Error] k (%d) excede el numero de pedidos en la lista.\n"), k);
            return NULL;
        }
        rapide = rapide->suivant;
    }
    if (rapide == NULL) {
        printf(S("[Erreur] k (%d) depasse le nombre de commandes de la liste.\n", "[Error] k (%d) exceeds the number of orders in the list.\n", "[Error] k (%d) excede el numero de pedidos en la lista.\n"), k);
        return NULL;
    }

    lent = tete;
    while (rapide->suivant != NULL) {
        lent = lent->suivant;
        rapide = rapide->suivant;
    }
    return lent;
}

/* 15. Deplacement des commandes terminees vers une liste separee */
void deplacerCommandesTerminees(Commande **source, Commande **terminees) {
    Commande *courant;
    Commande *precedent;
    Commande *aDeplacer;
    Commande **queue;

    if (source == NULL || terminees == NULL) return;

    courant = *source;
    precedent = NULL;
    queue = terminees;
    while (*queue != NULL) {
        queue = &((*queue)->suivant);
    }

    while (courant != NULL) {
        aDeplacer = courant;
        courant = courant->suivant;

        if (aDeplacer->etat == ETAT_TERMINEE) {
            if (precedent == NULL) {
                *source = courant;
            } else {
                precedent->suivant = courant;
            }
            aDeplacer->suivant = NULL;
            *queue = aDeplacer;
            queue = &(aDeplacer->suivant);
        } else {
            precedent = aDeplacer;
        }
    }
}

/* 16. Recherche des clients communs entre deux listes (sans repetition) */
void afficherClientsCommuns(Commande *l1, Commande *l2) {
    const Commande *a;
    const Commande *b;
    char nomsVus[2000];
    char motif[MAX_NOM + 2];
    int nb = 0;
    size_t pos = 0;

    nomsVus[0] = '\0';

    if (l1 == NULL || l2 == NULL) {
        printf(S("[Info] Une des deux listes est vide : aucun client commun.\n", "[Info] One of the two lists is empty: no common customers.\n", "[Info] Una de las dos listas esta vacia: no hay clientes comunes.\n"));
        return;
    }

    printf(S("\nClients ayant commande dans les deux services :\n", "\nCustomers who ordered in both services:\n", "\nClientes que pidieron en ambos servicios:\n"));
    for (a = l1; a != NULL; a = a->suivant) {
        for (b = l2; b != NULL; b = b->suivant) {
            if (strcmp(a->nomClient, b->nomClient) == 0) {
                snprintf(motif, sizeof(motif), "|%s|", a->nomClient);
                if (strstr(nomsVus, motif) == NULL) {
                    if (pos + strlen(motif) + 2 < sizeof(nomsVus)) {
                        strcat(nomsVus, motif);
                        pos += strlen(motif);
                        printf("  - %s\n", a->nomClient);
                        nb++;
                    }
                }
                break;
            }
        }
    }
    if (nb == 0) {
        printf(S("  (Aucun client commun)\n", "  (No common customers)\n", "  (Ningun cliente comun)\n"));
    } else {
        printf(S("Total : %d client(s) commun(s).\n", "Total: %d common customer(s).\n", "Total: %d cliente(s) comun(es).\n"), nb);
    }
}

/* 17. Extraction des commandes d'un client (nouvelle liste, ordre conserve) */
Commande* extraireCommandesClient(Commande *source, const char *nom) {
    Commande *resultat = NULL;
    Commande **queue = &resultat;
    Commande *courant = source;

    while (courant != NULL) {
        if (strcmp(courant->nomClient, nom) == 0) {
            Commande *copie = (Commande *)malloc(sizeof(Commande));
            if (copie == NULL) {
                printf(S("[Erreur] Allocation memoire echouee.\n", "[Error] Memory allocation failed.\n", "[Error] Fallo de asignacion de memoria.\n"));
                break;
            }
            *copie = *courant;
            copie->suivant = NULL;
            *queue = copie;
            queue = &(copie->suivant);
        }
        courant = courant->suivant;
    }
    return resultat;
}
/* -------------------------------------------------------------------------- */
/*                   Partie 3 : Statistiques et gestion                         */
/* -------------------------------------------------------------------------- */

/* 1. Nombre total de commandes */
int nombreTotalCommandes(const Commande *tete) {
    return compterCommandes(tete);
}

/* 2. Commande ayant le montant le plus eleve */
Commande* commandeMontantMax(Commande *tete) {
    Commande *max = tete;
    Commande *courant = tete;

    while (courant != NULL) {
        if (courant->montant > max->montant) {
            max = courant;
        }
        courant = courant->suivant;
    }
    return max;
}

/* 3. Montant moyen des commandes */
double montantMoyen(const Commande *tete) {
    int n = compterCommandes(tete);
    if (n == 0) return 0.0;
    return calculerMontantTotal(tete) / n;
}

/* 4. Client ayant passe le plus grand nombre de commandes */
void clientPlusFidele(const Commande *tete) {
    const Commande *courant;
    const Commande *meilleur = NULL;
    char nomsVus[2000];
    char motif[MAX_NOM + 2];
    int meilleurCompte = 0;
    size_t pos = 0;

    nomsVus[0] = '\0';

    if (tete == NULL) {
        printf(S("5. Client ayant le plus de commandes         : (aucun)\n", "5. Most loyal customer                       : (none)\n", "5. Cliente con mas pedidos                   : (ninguno)\n"));
        return;
    }

    for (courant = tete; courant != NULL; courant = courant->suivant) {
        int compte = 0;
        const Commande *tmp;

        snprintf(motif, sizeof(motif), "|%s|", courant->nomClient);
        if (strstr(nomsVus, motif) != NULL) {
            continue;
        }
        if (pos + strlen(motif) + 2 < sizeof(nomsVus)) {
            strcat(nomsVus, motif);
            pos += strlen(motif);
        }

        for (tmp = tete; tmp != NULL; tmp = tmp->suivant) {
            if (strcmp(tmp->nomClient, courant->nomClient) == 0) {
                compte++;
            }
        }
        if (compte > meilleurCompte) {
            meilleurCompte = compte;
            meilleur = courant;
        }
    }

    if (meilleur != NULL) {
        printf(S("5. Client ayant le plus de commandes         : %s (%d commande(s))\n", "5. Most loyal customer                       : %s (%d order(s))\n", "5. Cliente con mas pedidos                   : %s (%d pedido(s))\n"),
               meilleur->nomClient, meilleurCompte);
    } else {
        printf(S("5. Client ayant le plus de commandes         : (aucun)\n", "5. Most loyal customer                       : (none)\n", "5. Cliente con mas pedidos                   : (ninguno)\n"));
    }
}

/* 5. Compter les commandes selon leur type */
void compterParType(const Commande *tete, int *nbSurPlace, int *nbAEmporter) {
    const Commande *courant = tete;
    *nbSurPlace = 0;
    *nbAEmporter = 0;
    while (courant != NULL) {
        if (courant->type == TYPE_SUR_PLACE) (*nbSurPlace)++;
        else if (courant->type == TYPE_A_EMPORTER) (*nbAEmporter)++;
        courant = courant->suivant;
    }
}

/* 6. Compter les commandes selon leur etat */
void compterParEtat(const Commande *tete, int *nbAttente, int *nbPreparation, int *nbTerminee) {
    const Commande *courant = tete;
    *nbAttente = 0;
    *nbPreparation = 0;
    *nbTerminee = 0;
    while (courant != NULL) {
        if (courant->etat == ETAT_EN_ATTENTE) (*nbAttente)++;
        else if (courant->etat == ETAT_EN_PREPARATION) (*nbPreparation)++;
        else if (courant->etat == ETAT_TERMINEE) (*nbTerminee)++;
        courant = courant->suivant;
    }
}

/* 7. Montant total des commandes terminees */
double montantTotalTerminees(const Commande *tete) {
    double total = 0.0;
    const Commande *courant = tete;
    while (courant != NULL) {
        if (courant->etat == ETAT_TERMINEE) {
            total += courant->montant;
        }
        courant = courant->suivant;
    }
    return total;
}

/* 8. Nombre de commandes en attente */
int nombreCommandesEnAttente(const Commande *tete) {
    int n = 0;
    const Commande *courant = tete;
    while (courant != NULL) {
        if (courant->etat == ETAT_EN_ATTENTE) n++;
        courant = courant->suivant;
    }
    return n;
}

/* 9. Comparer deux listes selon leur montant total */
void comparerDeuxListes(const Commande *l1, const Commande *l2) {
    double t1 = calculerMontantTotal(l1);
    double t2 = calculerMontantTotal(l2);

    printf(S("Montant total liste 1 : %.2f DA\n", "Total amount list 1: %.2f DA\n", "Monto total lista 1: %.2f DA\n"), t1);
    printf(S("Montant total liste 2 : %.2f DA\n", "Total amount list 2: %.2f DA\n", "Monto total lista 2: %.2f DA\n"), t2);

    if (t1 > t2) {
        printf(S("=> La liste 1 a le montant total le plus eleve (ecart : %.2f DA).\n",
                 "=> List 1 has the highest total amount (difference: %.2f DA).\n",
                 "=> La lista 1 tiene el monto total mas alto (diferencia: %.2f DA).\n"), t1 - t2);
    } else if (t2 > t1) {
        printf(S("=> La liste 2 a le montant total le plus eleve (ecart : %.2f DA).\n",
                 "=> List 2 has the highest total amount (difference: %.2f DA).\n",
                 "=> La lista 2 tiene el monto total mas alto (diferencia: %.2f DA).\n"), t2 - t1);
    } else {
        printf(S("=> Les deux listes ont le meme montant total.\n",
                 "=> Both lists have the same total amount.\n",
                 "=> Ambas listas tienen el mismo monto total.\n"));
    }
}

/* 10. Sauvegarde des commandes dans un fichier texte */
int sauvegarderCommandes(const Commande *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "w");
    const Commande *courant;
    int ordre = 1;

    if (f == NULL) {
        printf(S("[Erreur] Impossible d'ouvrir le fichier \"%s\" en ecriture.\n", "[Error] Cannot open file \"%s\" for writing.\n", "[Error] No se puede abrir el archivo \"%s\" para escritura.\n"), nomFichier);
        return 0;
    }

    fprintf(f, "# Format : id|nomClient|numTable|nbPersonnes|type|montant|etat|ordreArrivee\n");
    courant = tete;
    while (courant != NULL) {
        fprintf(f, "%d|%s|%d|%d|%d|%.2f|%d|%d\n",
                courant->id,
                courant->nomClient,
                courant->numTable,
                courant->nbPersonnes,
                courant->type,
                courant->montant,
                courant->etat,
                ordre++);
        courant = courant->suivant;
    }

    fclose(f);
    printf(S("[OK] %d commande(s) sauvegardee(s) dans \"%s\".\n", "[OK] %d order(s) saved to \"%s\".\n", "[OK] %d pedido(s) guardado(s) en \"%s\".\n"),
           compterCommandes(tete), nomFichier);
    return 1;
}

/* 11. Chargement des commandes depuis un fichier texte */
Commande* chargerCommandes(const char *nomFichier, int *prochainId, int *prochainOrdre) {
    FILE *f = fopen(nomFichier, "r");
    Commande *tete = NULL;
    Commande **queue = &tete;
    char ligne[512];
    int id, table, nbPersonnes, type, etat, ordre;
    double montant;
    char nom[MAX_NOM];
    int maxId = 0;
    int maxOrdre = 0;
    int n = 0;

    if (f == NULL) {
        printf(S("[Erreur] Fichier \"%s\" introuvable ou illisible.\n", "[Error] File \"%s\" not found or unreadable.\n", "[Error] Archivo \"%s\" no encontrado o ilegible.\n"), nomFichier);
        return NULL;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        Commande *c;
        int champs;
        if (ligne[0] == '#' || ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }
        /* Nouveau format (8 champs) : id|nom|table|nbPersonnes|type|montant|etat|ordre */
        champs = sscanf(ligne, "%d|%99[^|]|%d|%d|%d|%lf|%d|%d",
                        &id, nom, &table, &nbPersonnes, &type, &montant, &etat, &ordre);
        if (champs == 8) {
            /* ok */
        } else if (sscanf(ligne, "%d|%99[^|]|%d|%d|%lf|%d|%d",
                          &id, nom, &table, &type, &montant, &etat, &ordre) == 7) {
            /* Ancien format (7 champs) : compatibilite */
            nbPersonnes = (type == TYPE_A_EMPORTER) ? 0 : 1;
        } else {
            printf(S("[Attention] Ligne ignoree (format invalide) : %s", "[Warning] Line ignored (invalid format): %s", "[Advertencia] Linea ignorada (formato invalido): %s"), ligne);
            continue;
        }

        c = (Commande *)malloc(sizeof(Commande));
        if (c == NULL) {
            printf(S("[Erreur] Allocation memoire echouee lors du chargement.\n", "[Error] Memory allocation failed during loading.\n", "[Error] Fallo de asignacion de memoria durante la carga.\n"));
            break;
        }
        c->id = id;
        strncpy(c->nomClient, nom, MAX_NOM - 1);
        c->nomClient[MAX_NOM - 1] = '\0';
        c->numTable = table;
        c->nbPersonnes = (nbPersonnes < 0) ? 0 : nbPersonnes;
        c->type = (type == TYPE_A_EMPORTER) ? TYPE_A_EMPORTER : TYPE_SUR_PLACE;
        c->montant = montant;
        c->etat = (etat >= 0 && etat <= 2) ? etat : ETAT_EN_ATTENTE;
        c->ordreArrivee = n + 1;
        c->suivant = NULL;

        *queue = c;
        queue = &(c->suivant);
        n++;

        if (id > maxId) maxId = id;
        if (c->ordreArrivee > maxOrdre) maxOrdre = c->ordreArrivee;
        (void)ordre;
    }

    fclose(f);

    if (prochainId != NULL && maxId >= *prochainId) {
        *prochainId = maxId + 1;
    }
    if (prochainOrdre != NULL && maxOrdre >= *prochainOrdre) {
        *prochainOrdre = maxOrdre + 1;
    }

    printf(S("[OK] %d commande(s) chargee(s) depuis \"%s\".\n", "[OK] %d order(s) loaded from \"%s\".\n", "[OK] %d pedido(s) cargado(s) desde \"%s\".\n"), n, nomFichier);
    return tete;
}

/* Affichage complet des statistiques */
void afficherStatistiques(Commande *tete, Commande *liste2) {
    int nbSurPlace = 0;
    int nbAEmporter = 0;
    int nbAttente = 0;
    int nbPreparation = 0;
    int nbTerminee = 0;
    Commande *max;

    printf(S("\n=============================== STATISTIQUES ===============================\n", "\n=============================== STATISTICS =================================\n", "\n=============================== ESTADISTICAS ===============================\n"));

    printf(S("1. Nombre total de commandes                 : %d\n", "1. Total number of orders                    : %d\n", "1. Numero total de pedidos                   : %d\n"), nombreTotalCommandes(tete));
    printf(S("2. Montant total de toutes les commandes     : %.2f DA\n", "2. Total amount of all orders                : %.2f DA\n", "2. Monto total de todos los pedidos          : %.2f DA\n"), calculerMontantTotal(tete));

    max = commandeMontantMax(tete);
    if (max != NULL) {
        printf(S("3. Commande avec le montant le plus eleve    : ID %d (%s), %.2f DA\n", "3. Order with highest amount                 : ID %d (%s), %.2f DA\n", "3. Pedido con el monto mas alto              : ID %d (%s), %.2f DA\n"),
               max->id, max->nomClient, max->montant);
    } else {
        printf(S("3. Commande avec le montant le plus eleve    : (liste vide)\n", "3. Order with highest amount                 : (empty list)\n", "3. Pedido con el monto mas alto              : (lista vacia)\n"));
    }

    printf(S("4. Montant moyen des commandes               : %.2f DA\n", "4. Average order amount                      : %.2f DA\n", "4. Monto promedio de pedidos                 : %.2f DA\n"), montantMoyen(tete));

    clientPlusFidele(tete);

    compterParType(tete, &nbSurPlace, &nbAEmporter);
    printf(S("6. Commandes sur place                       : %d\n", "6. Dine-in orders                            : %d\n", "6. Pedidos en el local                       : %d\n"), nbSurPlace);
    printf(S("   Commandes a emporter                      : %d\n", "   Takeaway orders                           : %d\n", "   Pedidos para llevar                       : %d\n"), nbAEmporter);

    compterParEtat(tete, &nbAttente, &nbPreparation, &nbTerminee);
    printf(S("7. Commandes en attente                      : %d\n", "7. Pending orders                            : %d\n", "7. Pedidos en espera                         : %d\n"), nbAttente);
    printf(S("   Commandes en preparation                  : %d\n", "   Orders in preparation                     : %d\n", "   Pedidos en preparacion                    : %d\n"), nbPreparation);
    printf(S("   Commandes terminees                       : %d\n", "   Completed orders                          : %d\n", "   Pedidos terminados                        : %d\n"), nbTerminee);

    printf(S("8. Montant total des commandes terminees     : %.2f DA\n", "8. Total amount of completed orders          : %.2f DA\n", "8. Monto total de pedidos terminados         : %.2f DA\n"), montantTotalTerminees(tete));
    printf(S("9. Nombre de commandes en attente            : %d\n", "9. Number of pending orders                  : %d\n", "9. Numero de pedidos en espera               : %d\n"), nombreCommandesEnAttente(tete));

    printf(S("10. Comparaison avec la liste du service 2   :\n", "10. Comparison with service 2 list           :\n", "10. Comparacion con la lista del servicio 2  :\n"));
    comparerDeuxListes(tete, liste2);

    printf("=========================================================================\n");
}
