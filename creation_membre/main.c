#include <stdio.h>
#include <stdlib.h>

struct membre
{
    char prenom[50],nom[50],email[50];
    int score;

};


void lecture();


int main()
{
    FILE *f;
    struct membre fiche;
    f=fopen("membre.dat","ab"); // pour ecrire par la suite
    if(f)
    {
        do
        {
            fflush(stdin);
            printf("\nPrenom? ");
            gets(fiche.prenom);
            if(strcmp(fiche.prenom,"*")!=0)
            {
                fflush(stdin);
                printf("\nNom? ");
                gets(fiche.nom);
                fflush(stdin);
                printf("\nemail? ");
                gets(fiche.email);
                fiche.score=0;
                fwrite(&fiche,sizeof(fiche),1,f);
            }

        }
        while(strcmp(fiche.prenom,"*")!=0);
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
    struct membre tmp;
    f=fopen("membre.dat","rb");
    if(f)
    {
        x=fread(&tmp,sizeof(tmp),1,f);
        while(!feof(f))
        {
            printf("\nPrenom: %-5s,Nom: %-5s, Email: %-5s, Score: %-5d ",tmp.prenom, tmp.nom,tmp.email,tmp.score);
            fread(&tmp,sizeof(tmp),1,f);

        }
        fclose(f);
    }
    else
    {
        printf("\nfichier inexistant!");
    }
}

