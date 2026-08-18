#include <stdio.h>
#include <stdlib.h>

struct avis
{
    char email_membre[100];
    int note_jeu;
    char avis[500],nom_jeu[50];

};


void lecture();


int main()
{
    FILE *f;
    struct avis fiche;
    f=fopen("avis.dat","ab"); // pour ecrire par la suite
    if(f)
    {
        do
        {
            fflush(stdin);
            printf("\nEmail d'un membre deja inscrit? ");
            gets(fiche.email_membre);
            if(strcmp(fiche.email_membre,"*")!=0)
            {
                fflush(stdin);
                printf("\nNom du jeu? ");
                gets(fiche.nom_jeu);
                fflush(stdin);
                printf("\nNote du jeu (sur 10)? ");
                scanf("%d",&fiche.note_jeu);
                fflush(stdin);
                printf("\nAvis par rapport au jeu? ");
                gets(fiche.avis);
                fwrite(&fiche,sizeof(fiche),1,f);
            }

        }
        while(strcmp(fiche.email_membre,"*")!=0);
        fclose(f);
        lecture();

    }
    else
    {
        printf("\nprobleme fichier");
    }

    return 0;
}

void lecture()
{
    FILE *f;
    int x;
    struct avis tmp;
    f=fopen("avis.dat","rb");
    if(f)
    {
        x=fread(&tmp,sizeof(tmp),1,f);
        while(!feof(f))
        {
            printf("\nEmail: %-5s|| Nom du jeu: %-5s || Note: %-5d || Avis: %-15s ",tmp.email_membre,tmp.nom_jeu,tmp.note_jeu, tmp.avis);
            fread(&tmp,sizeof(tmp),1,f);

        }
        fclose(f);
    }
    else
    {
        printf("\nfichier inexistant!");
    }
}

