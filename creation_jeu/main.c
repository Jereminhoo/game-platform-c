#include <stdio.h>
#include <stdlib.h>

struct jeu
{
    char nom[30],regle[500];
    char difficulte_jeu[10];

};


void lecture();


int main()
{
    FILE *f;
    struct jeu fiche;
    f=fopen("jeu.dat","ab"); // pour ecrire par la suite
    if(f)
    {
        do
        {
            fflush(stdin);
            printf("\Nom du jeu? ");
            gets(fiche.nom);
            if(strcmp(fiche.nom,"*")!=0)
            {
                fflush(stdin);
                printf("\nDifficult%c du jeu? ",130);
                gets(fiche.difficulte_jeu);
                fflush(stdin);
                printf("\nRegle du jeu? ");
                gets(fiche.regle);
                fwrite(&fiche,sizeof(fiche),1,f);
            }

        }
        while(strcmp(fiche.nom,"*")!=0);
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
    int i=0;
    FILE *f;
    int x;
    struct jeu tmp;
    f=fopen("jeu.dat","rb");
    if(f)
    {
        x=fread(&tmp,sizeof(tmp),1,f);
        while(!feof(f))
        {
            i++;
            printf("\nNom: %-5s|| Difficulte du jeu: %-5s || Regle: %-5s ",tmp.nom,tmp.difficulte_jeu,tmp.regle);
            printf("\n----------------------------------------------------------------------------------------------------\n");
            fread(&tmp,sizeof(tmp),1,f);

        }
        fclose(f);
    }
    else
    {
        printf("\nfichier inexistant!");
    }
    printf("\nNOMBRE DE JEUX: %d",i);

}

