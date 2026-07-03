#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Déclaration des fonctions */
int comparerFichiers(char nom1[50], char nom2[50]);
void concatenerFichiers(char nom1[50], char nom2[50]);
void remplacerMot(char nomFichier[50], char ancienMot[50], char nouveauMot[50]);
void afficherMenu();

/* Fonction 1 : comparaison de fichiers */
int comparerFichiers(char nom1[50], char nom2[50]) {
    FILE *fichier1, *fichier2;
    int caractere1, caractere2;

    fichier1 = fopen(nom1, "r");
    if (fichier1 == NULL) {
        printf("Erreur ouverture du fichier %s\n", nom1);
        return -1;
    }

    fichier2 = fopen(nom2, "r");
    if (fichier2 == NULL) {
        printf("Erreur ouverture du fichier %s\n", nom2);
        fclose(fichier1);
        return -1;
    }

    while (1) {
        caractere1 = fgetc(fichier1);
        caractere2 = fgetc(fichier2);

        if (caractere1 != caractere2) {
            fclose(fichier1);
            fclose(fichier2);
            return 0;
        }

        if (caractere1 == EOF && caractere2 == EOF) {
            fclose(fichier1);
            fclose(fichier2);
            return 1;
        }
    }
}

/* Fonction 2 : concaténation de fichiers */
void concatenerFichiers(char nom1[50], char nom2[50]) {
    FILE *fichier1, *fichier2, *fichierSortie;
    
    char nomSortie[50];
    
    int caractere;

    printf("Nom du fichier de sortie : ");
    scanf("%s", nomSortie);

    fichier1 = fopen(nom1, "r");
    if (fichier1 == NULL) {
        printf("Erreur ouverture du fichier %s\n", nom1);
        return;
    }

    fichier2 = fopen(nom2, "r");
    if (fichier2 == NULL) {
        printf("Erreur ouverture du fichier %s\n", nom2);
        fclose(fichier1);
        return;
    }

    fichierSortie = fopen(nomSortie, "w");
    if (fichierSortie == NULL) {
        printf("Erreur création du fichier %s\n", nomSortie);
        fclose(fichier1);
        fclose(fichier2);
        return;
    }

    while ((caractere = fgetc(fichier1)) != EOF)
        fputc(caractere, fichierSortie);

    while ((caractere = fgetc(fichier2)) != EOF)
        fputc(caractere, fichierSortie);

    fclose(fichier1);
    fclose(fichier2);
    fclose(fichierSortie);

    printf("Concaténation réussie\n");
}

/* Fonction 3 : remplacement de mot */

void remplacerMot(char nomFichier[50], char ancienMot[50], char nouveauMot[50]) {
    FILE *fichier, *fichierTemp;
    char ligne[1000];
    char nouvelleLigne[1000];
    char *position;
    int compteur = 0;

    fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur ouverture du fichier %s\n", nomFichier);
        return;
    }

    fichierTemp = fopen("temp.txt", "w");
    if (fichierTemp == NULL) {
        printf("Erreur création fichier temporaire\n");
        fclose(fichier);
        return;
    }

    while (fgets(ligne, sizeof(ligne), fichier)) {
        char *debut = ligne;
        nouvelleLigne[0] = '\0';

        while ((position = strstr(debut, ancienMot)) != NULL) {
            strncat(nouvelleLigne, debut, position - debut);
            strcat(nouvelleLigne, nouveauMot);
            debut = position + strlen(ancienMot);
            compteur++;
        }

        strcat(nouvelleLigne, debut);
        fputs(nouvelleLigne, fichierTemp);
    }

    fclose(fichier);
    fclose(fichierTemp);

    remove(nomFichier);
    rename("temp.txt", nomFichier);

    printf("Remplacement terminé : %d occurrence(s)\n", compteur);
}

/* Menu */
void afficherMenu() {
    printf("\n=========== MENU ===========\n");
    printf("1. Comparer deux fichiers\n");
    printf("2. Concaténer deux fichiers\n");
    printf("3. Remplacer un mot\n");
    printf("4. Quitter\n");
    printf("============================\n");
    printf("Votre choix : ");
}

/* Programme principal */
int main() {
    int choix;
    char fichierA[50], fichierB[50];
    char motAncien[50], motNouveau[50];
    int resultat;

    do {
        afficherMenu();
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Premier fichier : ");
                scanf("%s", fichierA);
                printf("Deuxième fichier : ");
                scanf("%s", fichierB);

                resultat = comparerFichiers(fichierA, fichierB);

                if (resultat == 1)
                    printf("Fichiers identiques\n");
                else if (resultat == 0)
                    printf("Fichiers différents\n");
                else
                    printf("Erreur de comparaison\n");
                break;

            case 2:
                printf("Premier fichier : ");
                scanf("%s", fichierA);
                printf("Deuxième fichier : ");
                scanf("%s", fichierB);
                concatenerFichiers(fichierA, fichierB);
                break;

            case 3:
                printf("Nom du fichier : ");
                scanf("%s", fichierA);
                printf("Mot à remplacer : ");
                scanf("%s", motAncien);
                printf("Nouveau mot : ");
                scanf("%s", motNouveau);
                remplacerMot(fichierA, motAncien, motNouveau);
                break;

            case 4:
                printf("Au revoir\n");
                break;

            default:
                printf("Choix invalide\n");
        }
    } while (choix != 4);

    return 0;
}