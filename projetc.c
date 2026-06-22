#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Constantes ---
#define MAX_CLIENTS 100
#define MAX_COMPTES 200
#define SOLDE_MIN 1000.0
#define LIMITE_RETRAIT 700.0
#define LIMITE_VIREMENT 5000.0

// --- Structures ---
typedef struct {
    int id_client;
    char nom[50];
    char prenom[50];
    char profession[50];
    char num_tel[15];
} Client;

typedef struct {
    int id_compte;
    int id_client;
    float solde;
    char date_ouverture[11];
} Compte;


Client liste_clients[MAX_CLIENTS];
int nb_clients = 0;
Compte liste_comptes[MAX_COMPTES];
int nb_comptes = 0;



int existeClient(int id) {
    for (int i = 0; i < nb_clients; i++) {
        if (liste_clients[i].id_client == id) return 1;
    }
    return 0;
}

int trouverIndiceClient(int id) {
    for (int i = 0; i < nb_clients; i++) {
        if (liste_clients[i].id_client == id) return i;
    }
    return -1;
}

int existeCompte(int id) {
    for (int i = 0; i < nb_comptes; i++) {
        if (liste_comptes[i].id_compte == id) return 1;
    }
    return 0;
}

int trouverIndiceCompte(int id) {
    for (int i = 0; i < nb_comptes; i++) {
        if (liste_comptes[i].id_compte == id) return i;
    }
    return -1;
}

// --- Gestion  Clients ---

void ajouterClient() {
    if (nb_clients >= MAX_CLIENTS) {
        printf("Erreur : Limite de clients atteinte.\n");
        return;
    }
    int id;
    printf("Entrez l'ID du nouveau client : "); scanf("%d", &id);

    if (existeClient(id)) {
        printf("Erreur : Ce client existe deja.\n");
        return;
    }

    liste_clients[nb_clients].id_client = id;
    printf("Nom : ");
     scanf("%s", liste_clients[nb_clients].nom);
    printf("Prenom : ");
     scanf("%s", liste_clients[nb_clients].prenom);
    printf("Profession : ");
     scanf("%s", liste_clients[nb_clients].profession);
    printf("Tel : ");
     scanf("%s", liste_clients[nb_clients].num_tel);

    nb_clients++;
    printf("Client ajoute avec succes !\n");
}

void modifierClient() {
    int id;
    printf("ID du client a modifier : "); scanf("%d", &id);
    int idx = trouverIndiceClient(id);
    if (idx == -1) {
        printf("Client introuvable.\n");
        return;
    }
    printf("Nouveau Nom : ");

     scanf("%s", liste_clients[idx].nom);
    printf("Nouvelle Profession : ");
     scanf("%s", liste_clients[idx].profession);
    printf("Nouveau Tel : ");
     scanf("%s", liste_clients[idx].num_tel);
    printf("Modification effectuee.\n");
}

void supprimerClient() {
    int id;
    char choix;

    printf("ID du client a supprimer : ");
    scanf("%d", &id);

    int idx = trouverIndiceClient(id);
    if (idx == -1) {
        printf("Client introuvable.\n");
        return;
    }

    printf("Etes-vous sur de vouloir supprimer ce client ? (O/N) : ");
    scanf(" %c", &choix);

    if (choix == 'N' || choix == 'n') {
        printf("Suppression annulee.\n");
        return;
    }

    for (int i = idx; i < nb_clients - 1; i++) {
        liste_clients[i] = liste_clients[i + 1];
    }
    nb_clients--;

    printf("Client supprime avec succes.\n");
}


void chercherClient() {
    int id;
    printf("ID du client a chercher : ");
    scanf("%d", &id);

    int idx = trouverIndiceClient(id);
    if (idx == -1) {
        printf("Client introuvable.\n");
        return;
    }

    printf("\n--- Client Trouve ---\n");
    printf("ID       : %d\n", liste_clients[idx].id_client);
    printf("Nom      : %s\n", liste_clients[idx].nom);
    printf("Prenom   : %s\n", liste_clients[idx].prenom);
    printf("Profession: %s\n", liste_clients[idx].profession);
    printf("Tel      : %s\n", liste_clients[idx].num_tel);
}


// --- Gestions Comptes ---

void ajouterCompte() {
    if (nb_comptes >= MAX_COMPTES)
        return;
    int id_c, id_cli;
    printf("ID Compte : ");
     scanf("%d", &id_c);
    if (existeCompte(id_c)) { 
            printf("Erreur : ID deja utilise.\n");
        return; }

    printf("ID Client proprietaire : ");
     scanf("%d", &id_cli);
    if (!existeClient(id_cli)) { 
            printf("Erreur : Ce client n'existe pas.\n");
       return; }

    float s;
    printf("Solde initial (Min %.0f DH) : ", SOLDE_MIN); 
    scanf("%f", &s);
    if (s < SOLDE_MIN) { printf("Erreur : Solde trop bas.\n");
      return; }

    liste_comptes[nb_comptes].id_compte = id_c;
    liste_comptes[nb_comptes].id_client = id_cli;
    liste_comptes[nb_comptes].solde = s;
    printf("Date (JJ/MM/AAAA) : ");
     scanf("%s", liste_comptes[nb_comptes].date_ouverture);
    nb_comptes++;
    printf("Compte cree avec succe.\n");
}

void consulterComptes() {
    printf("\n--- Liste des comptes ---\n");
    for (int i = 0; i < nb_comptes; i++) {
        printf("ID: %d | Client: %d | Solde: %.2f DH\n",
               liste_comptes[i].id_compte,
                liste_comptes[i].id_client,
                liste_comptes[i].solde);
    }
}

void fermerCompte() {
    int id;
    char choix;

    printf("ID du compte a fermer : ");
    scanf("%d", &id);

    int idx = trouverIndiceCompte(id);
    if (idx == -1) {
        printf("Compte introuvable.\n");
        return;
    }

    do {
        printf("Etes-vous sure de vouloir fermer ce compte ? (O/N) : ");
        scanf(" %c", &choix);

        if (choix == 'N' || choix == 'n') {
            printf("Fermeture annulee.\n");
            return;
        }

    } while (choix != 'O' && choix != 'o');

    for (int i = idx; i < nb_comptes - 1; i++) {
        liste_comptes[i] = liste_comptes[i + 1];
    }
    nb_comptes--;

    printf("Compte ferme avec succes.\n");
}



// --- Fonctions Operations ---

void effectuerRetrait() {
    int id; float mt;
    printf("ID Compte : ");
     scanf("%d", &id);
    int idx = trouverIndiceCompte(id);
    if (idx == -1) { 
       printf("Compte introuvable.\n");
       return; }

    printf("Montant retrait (Max %.0f) : ", LIMITE_RETRAIT); 
    scanf("%f", &mt);
    if (mt > LIMITE_RETRAIT || mt > liste_comptes[idx].solde) {
        printf("Operation refusee (Limite ou solde insuffisant).\n");
    } else {
        liste_comptes[idx].solde -= mt;
        printf("Retrait effectue");
    }
}

void effectuerVirement() {
    int id_src, id_dest; 
    float mt;
    printf("ID Source : ");
     scanf("%d", &id_src);
    int src = trouverIndiceCompte(id_src);
    printf("ID Destination : ");
     scanf("%d", &id_dest);
    int dest = trouverIndiceCompte(id_dest);

    if (src == -1 || dest == -1) {
        printf("Compte(s) introuvable(s).\n");
       return; }

    printf("Montant virement (Max %.0f) : ", LIMITE_VIREMENT);
     scanf("%f", &mt);
    if (mt > LIMITE_VIREMENT) {
        printf("Erreur : Le virement ne peut pas depasser 5000 DH.\n");
    } else if (mt > liste_comptes[src].solde) {
        printf("Erreur : Solde insuffisant.\n");
    } else {
        liste_comptes[src].solde -= mt;
        liste_comptes[dest].solde += mt;
        printf("Virement effectue avec succes.\n");
    }
}

// --- Menus ---

void menuGestionClients() {
    int choix;
    do {
        printf("\n--- GESTION CLIENTS ---\n");
        printf("1.Ajouter client\n2.Modifier client\n3.Supprimer client\n4.Chercher client\n5.Retour\nChoix : ");
        scanf("%d", &choix);

        if(choix==1) ajouterClient();
        if(choix==2) modifierClient();
        if(choix==3) supprimerClient();
        if(choix==4) chercherClient();

    } while(choix != 5);
}


void menuGestionComptes() {
    int choix;
    do {
        printf("\n--- GESTION COMPTES ---\n");
        printf(" 1.Ajouter compte\n 2.Consulter compte\n 3.Fermer un compte\n 4.Retour\n Choix : ");
        scanf("%d", &choix);

        if(choix==1) ajouterCompte();
        if(choix==2) consulterComptes();
        if(choix==3) fermerCompte();

    } while(choix != 4);
}

void menuGestionOperations() {
    int choix;
    do {
        printf("\n--- OPERATIONS ---\n1.Retrait \n2.Virement \n3.Retour\nChoix : ");
        scanf("%d", &choix);
        if(choix==1) effectuerRetrait();
        if(choix==2) effectuerVirement();
    } while(choix != 3);
}
int main() {
    char choix;
    do {
        printf("\n=== MENU PRINCIPAL ===\nA.Gestion de Clients \nB.Gestion de Comptes \nC.Gestion des Operations \nD.Quitter\nChoix : ");
        scanf(" %c", &choix);
        switch(choix) {
            case 'A': case 'a': menuGestionClients(); break;
            case 'B': case 'b': menuGestionComptes(); break;
            case 'C': case 'c': menuGestionOperations(); break;
        }
    } while(choix != 'D' && choix != 'd');
    return 0;
}