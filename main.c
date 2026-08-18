#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include <time.h>
// Initialisation des structures membre, jeu et avis
struct membre
{
    char prenom[50],nom[50],email[50];
    int score;

};

struct jeu
{
    char nom[30],regle[500];
    char difficulte_jeu[10];

};

struct avis
{
    char email_membre[100];
    int note_jeu;
    char avis[500],nom_jeu[30]; //ici, il vaut mieux mettre la même taille que le nom du jeu

};

/*C'EST TRES COMPLIQUE DE RESPECTER LA CONSIGNE DE +/- 15 LIGNES DE CODES PAR FONCTIONS,
Je n'ai pas encore de tableau dynamique */
//CERTAINS PARAMETRES SONT TEMPORAIRE, LE TEMPS DE L'AVANCEMENT DU PROJET
int menu(char*,int,int); // fonctions qui va m'aider a faire les memnus et sous menu
int saisie_choix(int,int); // fonction de saisie utiliser pour les menu
struct avis *connexion(struct membre*,int*,struct jeu*,int,struct avis*,int*); // procedure qui permet de se connecter ou s'inscrire
struct avis *login(struct membre*,int*,struct jeu *, int,struct avis*,int*);// proceedure pour se connecter
void remplir_tab_membre(struct membre*,int ,int*);// procedure qui permet de remplir un tableau de type membre avec le fichier "membre"
int recherche_email(struct membre*,int*,char*);// fonction de recherche pour la connexion, qui permet de voir si un membre est deja inscrit ou pas
void recherche(int*,int*,struct membre*,char*);
struct avis * inscription (struct membre*, int* ,struct jeu *, int,struct avis*,int*);// procedure d'inscription qui va remplir le vecteur de type membre s'il les inifos sont bien encode. Pas encore commencer
void avis(struct jeu*,int,struct avis*,int);// procedure de type avis qui va permettre de mettre les avis des jeux
struct avis * gestion(struct membre*,int*,struct jeu*,int,struct avis*,int*);// procedure ed gestion en cours qui sera dedié a l'administrateur
void saisie_controlee(char*,int,char*); // pour entrer soit O ou N en majuscule/minuscule
int rech_dicht(struct membre*,int* ,char*); // recherche dicho pour voir si dans l'inscription, on entre une adresse email deja contenu dans le fichier
int sinscrire(struct membre*p, int *taille,char*);// fonction pour s'inscrire
void verifier_email(char *);
int valide_nom_prenom(char*);// verifier qu'il n'y ait pas de chiffre dans les noms propre
int verifMot(char*); // verifier que dans les noms propres il y ait bien qu'une majuscule
void sinscrire2(struct membre*,int*,char*); //la partie 2 de l'inscription où on entre le nom et le prenom et l'adresse mail et on met tous ca dans le fichier
void saisie_prenom(char*);
void saisie_nom(char*); // les sous fonctions de la fonctions "sinscrire2" pour saisir le prenom et le nom sans que ca depasse 15 lignes
//void remplir_fichier_membre(struct membre*,int*,char*,char*,char*); // remplir le fichier membre avec les nouveaux membres
void ajoutMembre(struct membre*,int*,char*,char*,char*);// pour ajouter le membre durant l'insscription dans le fichier
void tri(struct membre*,int*); // tri en bulle sur l'email
void affiche(struct membre*,int*);// pour afficher les membre du fichier
void recherchePARemail(struct membre*,int*); // pour afficher tous les email et pouvoir choisir un email et modifier ses informations
void modifier_membre(struct membre *, int* , char *, char *); // modifier soit le prenoms, le nom ou l'adresse email d'un membre
void modif_membre(struct membre *, int* , char *,int); // modifier les elements du membre
void modif_email(struct membre *, int*,int); //saisir et modifier l'email
void remplir_tab_jeu(struct jeu*,int ,int*);// procedure qui permet de remplir un tableau de type jeu avec le fichier "jeu.dat"
void enregistrement(struct membre*,int);// pour l'enregistrement des données des membres et pouvoir modifier
struct avis * jeu_de(struct membre*, int*,struct jeu *, int,char*,struct avis*,int*,int);// fonction ou on peut soit jouer ou mettre un avis qui retourne un p de type struct avis
void jouer_de(struct membre*, int* ,struct jeu *, int,char*);
void jouer_de2(struct membre*,int *,int ,int,char*);
struct avis * jeu_devinette(struct membre*, int* ,struct jeu *, int,char*,struct avis*,int*,int);// fonction ou on peut soit jouer ou mettre un avis qui retourne un p de type struct avis
void jouer_devinette(struct membre *, int *, struct jeu*, int, char *);
int jouer_devinette2(struct membre*,int *,int);
void jouer_devinette3(int *,int *,int ,char *,int* );
struct avis * jeu_roulette_russe(struct membre*, int* ,struct jeu *, int,char*,struct avis*,int*,int);// fonction ou on peut soit jouer ou mettre un avis qui retourne un p de type struct avis
void jouer_roulette_russe(struct membre *, int *, struct jeu *, int, char*);
void jouer_roulette_russe2(struct membre*,int *,int ,int,char*);
struct avis * jeu_pile_face(struct membre*, int*,struct jeu *, int,char*,struct avis*,int*,int);// fonction ou on peut soit jouer ou mettre un avis qui retourne un p de type struct avis
void jouer_pile_face(struct membre*, int * ,struct jeu *, int , char* );
void jouer_pile_face2(struct membre*,int *,int ,int ,char*);
struct avis* avis_jeu(char*,struct avis*,int*,char*); //une fonction pour mettre les avis qui remplace les 3 fonctions ci-dessous
/*struct avis* avis_devinette(char*,struct avis*,int*);
struct avis* avis_roulette_russe(char*,struct avis*,int*);
struct avis* avis_pile_face(char*,struct avis*,int*);*/
void affiche_avis_jeu(struct avis*,int,int);//une fonction pour afficher les avis qui remplace egalement les 3 fonctions ci-dessous
/*void affiche_devinette(struct avis*,int);
void affiche_roulette_russe(struct avis*,int);
void affiche_pile_face(struct avis*,int);*/
struct avis* chargement(int*); //charger dynamiquement le tableau avis
void enregistrement_avis(struct avis*,int );// enregistrement des avis pour le prochaine lancement du projet
void tri_score(struct avis*,int);
//il manquait les déclarations de ces deux fonctions
void supprimer_membre(struct membre*,int*);
void menu_diverse(struct membre*,int*);
void recherche_score(struct membre*,int*);
void recherche_nom(struct membre*,int*);
void recherche_nom2(struct membre*,int*,char*,char*,int*);
void recherche_prenom(struct membre*,int*);
// system("cls");


int main()
{
    srand(time(NULL));
    printf("\033[0;92m"); // juste pour changer la couleur de l'ecriture en vert
    // initialisation des structures pour pouvoir les envoyer
    struct jeu jeux[10];
    struct membre joueurs[100];
    int taille,taille_jeu,taille_avis;
    struct avis *p=NULL;
    p=chargement(&taille_avis);
    printf("\nNombre d'avis : %d",taille_avis);
    remplir_tab_membre(joueurs,100,&taille); // procedure qui permet de remplir le vecteur "p" avce les infos des membres dans le fichiers
    remplir_tab_jeu(jeux,10,&taille_jeu); // procedure qui permet de remplir le vecteur "p" avce les infos des membres dans le fichiers
    printf("\ntaille des membres: %d",taille);
    printf("\ntaille des jeux: %d",taille_jeu);
    char option[4][50]={" Jouer"," Afficher les avis"," Gestionnaire"," FIN"}; // voici mon menu principal
    int reponse;
    do
    {
        reponse=menu(&option[0][0],4,50);

        switch(reponse)
        {
            case 1: p=connexion(joueurs,&taille,jeux,taille_jeu,p,&taille_avis);break; // Pour la connexion/l'inscription des membres, j'ai encoyé la taille par adresse pour que ca soit l'originale pourtant et que ca puisse faire l'enregistrement
           //dans connexion, il est possible que l'on ajoute un avis=> p peut changer et au début c'est sûr qu'il change vu qu'il est initilalisé à NULL
            //il faut donc récupérer la nouvelle valeur de p=> connexion devient une fonction
            case 2:avis(jeux,taille_jeu,p,taille_avis);break;
            case 3:p=gestion(joueurs,&taille,jeux,taille_jeu,p,&taille_avis);break;//administrateur qui peut ajouter,modifier,supprimer un membre ou voir leur score
            //ici taille va changer si on ajoute ou si on supprime : il faut en tenir compte => envoyer l'adresse de taille

            case 4:printf("\nFin du programme, salut!");break;

        }
    }
    while(reponse!=4);
    enregistrement(joueurs,taille);

    enregistrement_avis(p,taille_avis);


    return 0;
}

struct avis* chargement(int*taille)
{
    FILE*f;
    struct avis tmp;
    struct avis *p=NULL,*ancien;
    int cpt=0, flag=0;
    f=fopen("avis.dat","rb");
    if(f){
        fread(&tmp,sizeof(struct avis),1,f);
        while(!feof(f) && !flag){
            ancien=p;
            p=(struct avis*)realloc(p,(cpt+1)*sizeof(struct avis));
            if(p!=NULL){
                p[cpt]=tmp;
                cpt++;
                fread(&tmp,sizeof(struct avis),1,f);
            }
            else{
                flag=1;
                p=ancien;
            }
        }
        fclose(f);
        *taille=cpt;
    }else printf("\nFichier inexistant");
    return p;
}


void enregistrement(struct membre*p,int taille)
{
    FILE*f;
    int i;
    f=fopen("temporaire.dat","wb");
    if(f)
    {
        for(i=0;i<taille;i++)
        {
            fwrite(&p[i],sizeof(struct membre),1,f);
        }
        fclose(f);
        remove("membre.dat");
        rename("temporaire.dat","membre.dat");
    }
}



// fonction pour afficher les menu
int menu(char*p,int l,int c)
{
    int i,choix;
    for(i=0;i<l;i++)
    {
        printf("\n%d) %s.",i+1,p+i*c);
    }
    choix=saisie_choix(1,l);
    return choix;
}
// fonction de saisie qui permet de faire un controle de 1 à l, j'ai fais ainsin, car quand je rentrais des letres ca buggais et quand je rentrais 10 par exemple, ca me mettait le contenu du choix 1
int saisie_choix(int inf, int sup) {
    char choix[50]; // Pour stocker le caractère saisi et le caractère de fin de chaîne
    int nb,i, flag,flag2;

    do {
        flag = 0;
        flag2=0;
        fflush(stdin);
        printf("\nChoix? ");
        scanf("%s", choix); // Lire jusqu'à 2 caractères (un chiffre et le caractère de fin de chaîne)
        i=0;
        while(choix[i]!='\0') { // ca regarde d'abord si le choix contient une lettr epuis ca regarde si il est compris entre le inf et le sup
            if(choix[i]<'0' || choix[i]>'9'){
                flag = 1;
            }
            i++;
        }
        if(flag==0){
             nb = atoi(choix);
            if(nb>=inf && nb <=sup){
                    flag2=1;
                }else
                {
                    printf("\nErreur de saisie : Le nombre doit etre entre %d et %d.\n", inf, sup);
                }
        }else printf("\nLe choix ne doit pas contenir de lettres!");
    } while (flag==1 || flag2==0);
    return nb;
}

struct avis * connexion(struct membre* v, int *taille_membre,struct jeu* p, int taille_jeu,struct avis* a, int *taille_avis) //devient une fonction
{
    int choix;
    char ss_menu[3][50]={"\tSe connecter", "\t S'inscrire","\t Retour"}; // sous menu sans le munu "Jeu"
    do
    {
        choix=menu(&ss_menu[0][0],3,50);// pour que le sous menu s'affiche
        switch (choix)
        {
            case 1 : a=login(v,taille_membre,p,taille_jeu,a,taille_avis);break;// fonction si le membre veut se connecter, la fonction fait une recherche pour voir si son email est deja enregistrer. Si oui, il aura acces aux jeux
            //idem ici a peut changer vu que l'on peut ajouter un avis
            case 2 : a=inscription(v,taille_membre,p,taille_jeu,a,taille_avis);break; // fonction pour s'inscrire, il y'aura des controles de saisie
            //idem ici
            case 3 : ;break;
        }
    }
    while(choix!=3);
    return a;
}
//proceure d'inscription en cours
struct avis * inscription(struct membre*p,int *taille,struct jeu *j, int taille_jeu,struct avis* a, int *taille_avis)
{
    int valeur,i,k=0;
    char nom_jeu[10][30],email[100];
    valeur=sinscrire(p,taille,email);
    int choix;
    if(valeur==-1)
    {
        for(i=0;i<taille_jeu;i++){ // saisir tous les nom de jeu
            strcpy(nom_jeu[k],j[i].nom);
            k++;
        }
        strcpy(nom_jeu[k],"FIN");
        k++;
        printf("\tBienvenue %s",p[(*taille)-1].prenom);
        do
        {
            choix=menu(&nom_jeu[0][0],k,30); // affichage du menu (qui sera vidible seulement di membre inscrit) et a partir des noms de jeu contenu dans le fichier jeu.dat
            switch (choix)
            {
                case 1 : a=jeu_de(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break; //ici aussi jeu_de propose de déposer un avis => a peut changer
                case 2 : a=jeu_devinette(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break;
                case 3 : a=jeu_roulette_russe(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break;
                case 4 : a=jeu_pile_face(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break;
            }
        }
        while(choix!=k);
    }
    return a;
}
// fonction qui en appelle plusieurs autre qui va permettre de m'inscrire mais qui d'abord verifie si  l'email entrer est deja dans le fichier ou pas
int sinscrire(struct membre*p, int *taille,char*email)
{
    int i,valeur;
    char reponse[2];
    do{
        printf("\t\tEntrez votre adresse email: ");
        verifier_email(email); // fonction qui verifie la validité d'une adresse email
        tri(p,taille);
        valeur=rech_dicht(p,taille,email); // fonction de recherche dichotomique sur les email
        if(valeur!=-1) // ca veut dire que l'adresse existe deja
        {
            printf("\t\tL'adresse email saisie existe deja!");
            printf("\n");
            printf("\t\tVoulez vous resaisir? (O/N)");
            saisie_controlee(reponse,2,"OoNn");
        }
        else
        { // si l'adresse entré existe pas et est valide et bien, on fera ce qui suit
            printf("\t\tAdresse e-mail valide.\n");
            sinscrire2(p,taille,email);
        }
    }
    while((strcmp(reponse,"o")==0 || strcmp(reponse,"O")==0) && valeur!=-1);
    return valeur;
}

void sinscrire2(struct membre *p,int *taille,char *email)
{
    char prenom[50],nom[50];
    saisie_prenom(prenom);
    saisie_nom(nom);

    ajoutMembre(p,taille,email,prenom,nom);
}

void ajoutMembre(struct membre*p,int *taille, char*email,char*prenom,char*nom)
{
    strcpy(p[*taille].email,email);
    strcpy(p[*taille].prenom,prenom);
    strcpy(p[*taille].nom,nom);
    p[*taille].score=0;
    (*taille)++;

}

void saisie_prenom(char*prenom)
{
    int flag,k;
    do
    {
        fflush(stdin);
        printf("\t\tEntrez votre prenom: \n\t\t");
        gets(prenom);
        k=verifMot(prenom); // si k!=1 ca veut dire qu'il ya pas de majuscule soit trop de majuscule
        flag=valide_nom_prenom(prenom);
        if(flag==1)
        {
            printf("\t\tLe prenom contient des chiffres!\n");
        }
    }
    while(k!=1 || flag==1);
}

void saisie_nom(char*nom)
{
    int k2,flag2;
    do
    {
        fflush(stdin);
        printf("\t\tEntrez votre nom: \n\t\t");
        gets(nom);
        k2=verifMot(nom);// si k2!=1 ca veut dire qu'il ya pas de majuscule soit trop de majuscule
        flag2=valide_nom_prenom(nom);
        if(flag2==1)
        {
            printf("\t\tLe nom contient des chiffres! \n");
        }
    }
    while(k2!=1 || flag2==1);;
}

int verifMot(char *mot) {
    int i,majuscule = 0;
    if (isupper(mot[0])) // fonction pour verifier si une lettre est majuscule ou non
    {
        majuscule++;
    }
    i=1;
    while(mot[i] != '\0') {
        if (isupper(mot[i]))
        {
            majuscule++;
        }
        i++;
    }
    if (majuscule<1){
        printf("\tCa commence pas par une majuscule\n");
    }
    if (majuscule>1){
        printf("\tIl ya + d'une majuscule\n");
    }
    return majuscule;
}

int valide_nom_prenom(char *mot)
{
    int i,flag=0;
    while(mot[i]!='\0') { // ca regarde d'abord si le choix contient une lettr epuis ca regarde si il est compris entre le inf et le sup
    if(mot[i]>='0' && mot[i]<='9'){
        flag = 1;
    }
    i++;
    }
    return flag;
}
void verifier_email(char *email) {
    int flag;
    int flag2;
    int i;
    do{
        flag = 0;
        flag2 = 0;
        fflush(stdin);
        gets(email);
        for (i = 0; i < strlen(email); i++) {
            if (email[i] == '@') {
                flag = 1;
            }
            if (email[i] == '.') {
                flag2 = 1;
            }
        }
        if (!flag || !flag2) {
            printf("\tAdresse e-mail invalide. L'adresse e-mail doit contenir à la fois '@' et '.'. R%cessayer : ",130);
        }
    }
    while(flag==0 || flag2==0);
}
int rech_dicht(struct membre*p,int *taille,char*email)
{
    int gauche,droite,milieu,flag;
    gauche=0;
    droite=*taille-1;
    flag=-1;
    while(flag==-1 && gauche<=droite)
    {
        milieu=(gauche+droite)/2;
        if(strcmp(email,p[milieu].email)<0)
        {
            droite=milieu-1;
        }
        else if(strcmp(email,p[milieu].email)>0)
        {
            gauche=milieu+1;
        }
        else
        {
            flag=1;
        }
    }

    return flag;

}

struct avis *login(struct membre*p,int *taille,struct jeu *j, int taille_jeu,struct avis* a, int *taille_avis)
{
    int flag,i,k=0;
    char email[100],nom_jeu[10][30];
    flag=recherche_email(p,taille,email); // fonction pour voir si l'email encodée correspond à celui du fichier qui est repris dans le vecteur ducoup
    int choix;
    if(flag>=0){
        printf("\tBienvenue %s",p[flag].prenom);
        for(i=0;i<taille_jeu;i++){ // saisir tous les nom de jeu
            strcpy(nom_jeu[k],j[i].nom);
            k++;
        }
        strcpy(nom_jeu[k],"FIN");
        k++;
        do{
            choix=menu(&nom_jeu[0][0],k,30); // sous menu qui s'affiche seulement quand la connexion s'est bien passée
            switch (choix)
            {
                case 1 : a=jeu_de(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break; //ici aussi jeu_de propose de déposer un avis => a peut changer
                case 2 : a=jeu_devinette(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break;
                case 3 : a=jeu_roulette_russe(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break;
                case 4 : a=jeu_pile_face(p,taille ,j,taille_jeu,email,a,taille_avis,choix-1);break;
                case 5 : printf("\tNOUVEAU JEU!! en construction...\n");break;
            }
        }
        while(choix!=k); // tant que c'est plus petit que le nombre de nom de jeu, ca continue
    }

    return a;
}

// Voici comment j'ai rempli mon vecteur "p" des informations des membres contenu dans le fichier "membre"
void remplir_tab_membre(struct membre*p,int max,int*nb_membre)
{
    FILE*f;
    int i=0;
    f=fopen("membre.dat","rb");
    if(f)
    {
        fread(&p[i],sizeof(struct membre),1,f); // on lit et on stock
        while(!feof(f)&&i<max)
        {
            i++;
            fread(&p[i],sizeof(struct membre),1,f);

        }
        fclose(f);
        *nb_membre=i;
    }
    else
    {
        printf("\nfichier inexistant!");
    }
}

// Voici comment j'ai rempli mon vecteur "p" des informations des jeux contenu dans le fichier "jeu.dat"
void remplir_tab_jeu(struct jeu*p,int max,int*nb_jeu)
{
    FILE*f;
    int i=0;
    f=fopen("jeu.dat","rb");
    if(f)
    {
        fread(&p[i],sizeof(struct jeu),1,f); // on lit et on stock
        while(!feof(f)&&i<max)
        {
            i++;
            fread(&p[i],sizeof(struct jeu),1,f);

        }
        fclose(f);
        *nb_jeu=i;
    }
    else
    {
        printf("\nfichier inexistant!");
    }
}

int recherche_email(struct membre*p,int *nb_membre, char*email) // apres avoir rempli le vecteur, j'effectue une recherche
{
    int flag=-1,i;
    char reponse[2];
    do
    {

        recherche(&flag,nb_membre,p,email); // une autre recherche qui va permettre à la fonction d'etre moins longue
        if(flag==-1)
        {
            printf("\tEmail eronn%c, voulez vous resaisir? (O/N)",130);
            saisie_controlee(reponse,2,"OoNn");
        }
        //else  printf("\tBienvenue %s",p[flag].prenom);

    }
    while((strcmp(reponse,"o")==0 || strcmp(reponse,"O")==0) && flag==-1);
    return flag; // le return qui va permettre au sous menu de s'afficher ou pas
}

void saisie_controlee(char*ch,int taille,char* autorized)
{
    int i,flag;
    do {fflush(stdin);
        gets(ch);
        flag=0;
        if(strlen(ch)<taille)
        {
            i=0;
            while(ch[i]!='\0' &&!flag){
                if(strchr(autorized, ch[i])){
                    i++;//changer les caractere dans "ch" jusqu'au '\0'
                }
                else flag=1;
            }
        }
        else flag=1;
        if(flag==1) printf("\tErreur de saisie: ");
    }
    while(flag==1);
}

void recherche(int*flag,int *nb_membre,struct membre*p,char*email)
{
    fflush(stdin);
    printf("\tEntrez votre adresse email: "); // "autertergmail.com" esr une adresse contenu dans le fichier
    gets(email);
    int i=0;
    while(*flag==-1 && i<*nb_membre){ // recherche si flag est ==0 est i est plus petit que la taille de membre, la boucle continue
        if(strcmp(email,p[i].email)==0){
            *flag=i;
        }else
        {
            i++;
        }
    }
}

// procedure avis qui va permettre de montrer les avis à l'aide de la structure avis je esuppose
void avis(struct jeu *j,int taille_jeu,struct avis*a,int taille_avis)
{
    int choix,k=0,i;
    char nom_jeu[10][30];
    for(i=0;i<taille_jeu;i++){ // saisir tous les nom de jeu
        strcpy(nom_jeu[k],j[i].nom);
        k++;
    }
    strcpy(nom_jeu[k],"FIN");
    k++;
    printf("\nAfficher les avis de: \n");
    do
    {  // non, il y a un problème à l'affichage car tu as k jeux et pas k+1 ! le paramètre correspond au nombre d'éléments
        choix=menu(&nom_jeu[0][0],k,30);// je dois envoyer k+1, car vu que la bpucle se termine seulement quand le choix est plus petit ou egale a k, si j'envoie pas k+1, ca va jamais se finir a cause du controle de saisie

       //ici, tu connais le choix et donc le nom du jeu : c'est nom_jeu[choix-1] : le traitement ci-dessous est le même quel que soit le jeu => tu peux certainement évitre le switch case
        if(choix!=k)
        {
            printf("\nVous avez choisi le jeu : %s",nom_jeu[choix-1]);
            affiche_avis_jeu(a,taille_avis,choix-1); //une seule fonction d'affichage

        }

    }

    while(choix!=k); // tant que le choix est plus petit ou egale a k, la boucle continue
}

void affiche_avis_jeu(struct avis*a,int taille_avis,int choix)
{
    int i;
    char nom_jeu[50];
    tri_score(a,taille_avis);
    if(choix==0){
        strcpy(nom_jeu,"Jeu de de");
    }else if(choix==1){
        strcpy(nom_jeu,"devinette");
    }else if(choix==2){
        strcpy(nom_jeu,"Roulette russe");
    }else if(choix==3){
        strcpy(nom_jeu,"Pile ou Face");
    } else printf("\nPas d'avis disponible");

    for(i=0;i<taille_avis;i++){
        if(strcmp(a[i].nom_jeu,nom_jeu)==0){
            printf("\nEmail: %-30s|| Nom du jeu: %-30s || Note: %-5d || Avis: %-50s ",a[i].email_membre,a[i].nom_jeu,a[i].note_jeu, a[i].avis);
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
        }
    }
}

/*void affiche_devinette(struct avis*a,int taille_avis)
{
    int i;
    for(i=0;i<taille_avis;i++)
    {
        if(strcmp(a[i].nom_jeu,"devinette")==0)
        {
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
            printf("\nEmail: %-30s|| Nom du jeu: %-30s || Note: %-5d || Avis: %-50s ",a[i].email_membre,a[i].nom_jeu,a[i].note_jeu, a[i].avis);
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
        }
    }
}

void affiche_roulette_russe(struct avis*a,int taille_avis)
{
    int i;
    for(i=0;i<taille_avis;i++)
    {
        if(strcmp(a[i].nom_jeu,"Roulette russe")==0)
        {
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
            printf("\nEmail: %-30s|| Nom du jeu: %-30s || Note: %-5d || Avis: %-50s ",a[i].email_membre,a[i].nom_jeu,a[i].note_jeu, a[i].avis);
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
        }
    }
}

void affiche_pile_face(struct avis*a,int taille_avis)
{
    int i;
    for(i=0;i<taille_avis;i++)
    {
        if(strcmp(a[i].nom_jeu,"Pile ou Face")==0)
        {
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
            printf("\nEmail: %-30s|| Nom du jeu: %-30s || Note: %-5d || Avis: %-50s ",a[i].email_membre,a[i].nom_jeu,a[i].note_jeu, a[i].avis);
            printf("\n--------------------------------------------------------------------------------------------------------------------\n");
        }
    }
}*/


struct avis* gestion(struct membre* p, int *taille,struct jeu* j, int taille_jeu,struct avis* a, int *taille_avis)
{
    tri(p,taille);//après les déclarations
    int choix;
    char code[10];
    fflush(stdin);
    printf("\tEntrez le code pour avoir acces au gestionnaire(code=CR7): ");
    gets(code);
    if(strcmp(code,"cr7")==0 || strcmp(code,"CR7")==0)
    {
        printf("\n\tAcc%cs au gestionnaire autoris%c!\n",138,130);
        char ss_menu[6][50]={"\t Modification des infos des membres", "\t Afficher les membres","\t Ajouter des membres qui arrivent pas seuls","\t Supprimer des membres","\t Recherche diverses","\t Retour"};
        do
        {
            choix=menu(&ss_menu[0][0],6,50);
            switch (choix)
            {
                case 1 :recherchePARemail(p,taille);break;
                case 2 :affiche(p,taille);break;
                case 3 : a=inscription(p,taille,j,taille_jeu,a,taille_avis);break;
                case 4 : supprimer_membre(p,taille);break;
                case 5 : menu_diverse(p,taille);break;
                case 6 : break;
            }
        }
        while(choix!=6);
    }
    else
    {
        printf("\n\tCode eronn%c",130);
    }
    return a;
}
void menu_diverse(struct membre*p,int*taille){
    int choix;
    char ss_menu[5][50]={"Recherche par prenom", "Recherche par nom","Recherche par score","Retour"};
    do
    {
        choix=menu(&ss_menu[0][0],4,50);
        switch (choix)
        {
            case 1 : recherche_prenom(p,taille);break;
            case 2 : recherche_nom(p,taille);break;
            case 3 : recherche_score(p,taille);break;
            case 4 : printf("\n\tretour au menu de gestion");
        }
    }
    while(choix!=4);
}

void recherche_prenom(struct membre*p,int*taille)
{
    char prenom[50];
    saisie_prenom(prenom);
    int i,flag=0;
    if(*taille!=0){
        for(i=0;i<*taille;i++){
            if(strcmp(p[i].prenom,prenom)==0){
                printf("\nNom: %-20s| Prenom: %-20s| Email: %-30s| Score: %-10d\n",p[i].nom, p[i].prenom, p[i].email, p[i].score);
                printf("------------------------------------------------------------------------------------------------------------------\n");
                flag=1;
            }
        }
        if(!flag) printf("\nAucun de nos membres a ce prenom");
    }else printf("\npas encore de donnees dans le tableau\n");

}


void recherche_nom(struct membre*p,int*taille)
{
    char name[50];
    int i,flag=0,choix,flag2,j,k=0;
    char noms[100][50];
    if(*taille!=0){
        for(i=0;i<*taille;i++){
            flag2=0;
            j=0;
            while(j<k && flag2==0){
                if(strcmp(p[i].nom,noms[j])==0){
                    flag2=1;
                }else j++;
            }
            if(flag2==0){
                strcpy(noms[k],p[i].nom);
                k++;
            }
        }
        choix=menu(&noms[0][0],k,50);
        printf("\nchoix effectue %d ",choix);
        strcpy(name, noms[choix-1]);
        recherche_nom2(p,taille,name,&noms[0][0],&flag);
    }
    else printf("\npas encore de donnees dans le tableau\n");
}

void recherche_nom2(struct membre*p,int*taille,char*name,char*noms,int*flag)
{
    printf("\nMembre du nom de %s:\n",name);
    for (int i = 0; i < *taille; i++)
    {
        if (strcmp(p[i].nom, name) == 0)
        {   *flag=1;
            printf("\nNom: %-20s| Prenom: %-20s| Email: %-30s| Score: %-10d\n",p[i].nom, p[i].prenom, p[i].email, p[i].score);
            printf("------------------------------------------------------------------------------------------------------------------\n");
        }
    }
    if(!*flag)
    {
        printf("\nce nom n'est pas reprise\n");
    }
}


void recherche_score(struct membre*p,int *taille)
{
    int prix;
    char note[5];
    printf("\nveuillez entrer une score maximal: ");
    saisie_controlee(note,5,"0123456789");
    prix= atoi(note);
    int i;
    if(*taille!=0){
        for(i=0;i<*taille;i++){
            if(prix>=p[i].score){
                printf("\nNom: %-20s| Prenom: %-20s| Email: %-30s| Score: %-10d\n",p[i].nom, p[i].prenom, p[i].email, p[i].score);
                printf("------------------------------------------------------------------------------------------------------------------\n");
            }
        }
    }else printf("\npas encore de donnees dans le tableau\n");

}

//tri par leur adresse email pour faciliter le recherche dichotomique
void tri(struct membre*p,int *taille)
{
    struct membre tmp;
    int flag=1,k=2,i;
    while(flag==1 && k<=*taille)
    {
        flag=0;
        for(i=0;i<=*taille-k;i++)
        {
            if(strcmp(p[i].email,p[i+1].email)>0)
            {
                tmp=p[i];
                p[i]=p[i+1];
                p[i+1]=tmp;
                flag=1;
            }
        }
        k++;
    }
}
void affiche(struct membre *p, int *taille)
{
    int i;
    for(i=0;i<*taille;i++)
    {
            printf("\nNom: %-20s| Prenom: %-20s| Email: %-30s| Score: %-10d\n",p[i].nom, p[i].prenom, p[i].email, p[i].score);
            printf("------------------------------------------------------------------------------------------------------------------\n");
    }
}

void recherchePARemail(struct membre *p, int *taille) {
    //ici, tu pourrais découper en plusieurs fonctions
    char emails[100][100],email[100]; // Tableau pour stocker les emails uniques
    int i,choix,flag2,j,k=0;
    if (*taille != 0) {
        for(i=0;i<*taille;i++){ // saisir tous les emails de facon unique (meme si il peut pas y  avoir deux email les meme, on est jamais sur de rien

            /*flag2=0;
            j=0;
            while(j<k && flag2==0){
                if(strcmp(p[i].email,emails[j])==0){
                    flag2=1;
                }
                else j++;
            }
            if(flag2==0){*/
                strcpy(emails[k],p[i].email);
                k++;
            //}
        }
        choix=menu(&emails[0][0],k,100);
        printf("\tChoix effectué : %d \n", choix);
        strcpy(email, emails[choix - 1]);

        modifier_membre(p, taille, email, "");
    } else {
        printf("\tPas encore de données dans le tableau\n");
    }
}

// Fonction pour modifier les membres
void modifier_membre(struct membre *p, int *taille, char *email, char *modifier) {
    char modif[50];
    for (int i = 0; i < *taille; i++) {
        if (strcmp(p[i].email, email) == 0) {
            printf("\tNom: %-20s| Prenom: %-20s| Email: %-30s| Score: %-10d\n", p[i].nom, p[i].prenom, p[i].email, p[i].score);
            printf("\nQu'est-ce que vous voulez modifier? (prenom, nom, adresse email) : ");
            scanf("%s", modif);
            // Convertir le texte en minuscules
            for (int cpt = 0; cpt<strlen(modif); cpt++) {
                modif[cpt] = tolower(modif[cpt]);
            }
            modif_membre(p,taille,modif,i);
        }
    }
}

void modif_membre(struct membre *p, int *taille, char *modif,int i){
    // modification basée sur la valeur de modif
    if (strcmp(modif, "nom") == 0) {
        printf("\nVous etes sur le point de changer le nom de %s\n", p[i].nom);
        saisie_nom(p[i].nom);
    } else if (strcmp(modif, "prenom") == 0) {
        printf("\nVous etes sur le point de changer le prenom de %s\n", p[i].prenom);
        saisie_prenom(p[i].prenom);
    } else if (strcmp(modif, "email") == 0) {
        printf("\nVous etes sur le point de changer l'adresse email de %s\n", p[i].email);
        modif_email(p,taille,i);
    } else {
        printf("\nOption non valide\n");
    }
    printf("\tNom: %-20s| Prenom: %-20s| Email: %-30s| Score: %-10d\n", p[i].nom, p[i].prenom, p[i].email, p[i].score);
}
// procedure qui regardde que l'email est correctement saisie, puis regarde que l'email est pas deja utilisé par un autre membre membre, si non, il va modifier l'email
void modif_email(struct membre *p, int *taille,int i){
    char reponse[2],email2[100];
    int flag3;
    do{
        flag3=-1;
        fflush(stdin);
        printf("\tEntrez une adresse email: ");
        verifier_email(email2);
        int cpt2=0;
        while(flag3==-1 && cpt2<*taille){
            if(strcmp(email2,p[cpt2].email)==0){
                flag3=cpt2;
            }else
            {
                cpt2++;
            }
        }
        if(flag3!=-1)
        {
            printf("\tEmail deja utilis%c, voulez vous resaisir? (O/N)",130);
            saisie_controlee(reponse,2,"OoNn");
        }
        else
        {
            strcpy(p[i].email,email2);
        }
    }
    while((strcmp(reponse,"o")==0 || strcmp(reponse,"O")==0) && flag3!=-1);
}


struct avis * jeu_de(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu,char*email,struct avis* a, int *taille_avis,int choix)
{//selon le choix-1, le nom_jeu va varier pour que tout soit fait dans 1 fonctioon et pas 4
    char option[3][50]={"1) Jouer","2) Mettre un avis","3) FIN"}; // voici mon menu principal
    char nom_jeu[50];
    if(choix==0){
        strcpy(nom_jeu,"Jeu de de");
    }else if(choix==1){
        strcpy(nom_jeu,"devinette");
    }else if(choix==2){
        strcpy(nom_jeu,"Roulette russe");
    }else if(choix==3){
        strcpy(nom_jeu,"Pile ou Face");
    } else printf("\nPas d'avis disponible");
    int reponse;
    do
    {
        reponse=menu(&option[0][0],3,50);

        switch(reponse)
        {
            case 1: jouer_de(p,taille_membre,j,taille_jeu,email);break;
            case 2: a=avis_jeu(email,a,taille_avis,nom_jeu);break; // le a va changer, retournera un pointeur struct avis
        }
    }
    while(reponse!=3);
    return a;
}
struct avis* avis_jeu(char* email, struct avis* p, int* taille_avis,char* nom_jeu)
{
    struct avis tmp,* ancien;
    char note[2], commentaire[500];
    int N;
    printf("\nveuillez mettre une note sur 5: ");
    saisie_controlee(note,2,"012345");
    N = atoi(note);
    printf("\nveuillez mettre un commentaire (sans caractere superflux s'il vous plait): ");
    fflush(stdin);
    gets(commentaire);
    tmp.note_jeu = N;
    strcpy(tmp.email_membre, email);
    strcpy(tmp.nom_jeu,nom_jeu); //ici tu pourrais avoir une variable qui contient le nom du jeu ! Le nom du jeu pourrait donc être un paramètre
    strcpy(tmp.avis, commentaire);
    ancien = p;
    p = realloc(p, ((*taille_avis) + 1) * sizeof(struct avis));
    if (p != NULL)
    {
        p[*taille_avis] = tmp;
        (*taille_avis)++;
    }
    else
    {
        printf("Erreur: Échec de l'allocation de mémoire.\n");
        p = ancien; // Revertir à l'ancien pointeur en cas d'échec de realloc
    }
    printf("\n%s, Vous avez une note de %d/5 pour le jeu: %s\nVoici votre commentaire: %s \n_______________________________________________________", p[(*taille_avis) - 1].email_membre, p[(*taille_avis) - 1].note_jeu, p[(*taille_avis) - 1].nom_jeu, p[(*taille_avis) - 1].avis);
    return p;
}



void jouer_de(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu, char* email)
{
    int nbAtrouver=rand() % 6 + 1,N;
    char n[2];
    printf("\nBIENVENUE DANS LE %s \n\n Un jeu de difficulte %s",j[0].nom,j[0].difficulte_jeu);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nVoici les regles:\n \033[0;31m %s \033[0;92m",j[0].regle);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nEntrez votre chiffre entre 1 a 6: ");
    saisie_controlee(n,2,"123456");
    N=atoi(n);
    jouer_de2(p,taille_membre,N,nbAtrouver,email);
}

void jouer_de2(struct membre*p,int *taille_membre,int N,int nbAtrouver,char*email)
{
    int score,i;
    if(N==nbAtrouver)
    {
        printf("\nGagn%c! :)",130);
        score=N*10;
        for (i = 0; i < *taille_membre; i++) {
            if (strcmp(p[i].email, email) == 0) {
                p[i].score=p[i].score+score;
                printf("\n%s, vous avez gagne %d points et vous avez actuellement %d points dans votre compte",p[i].prenom,score,p[i].score);
            }
        }
    }
    else
    {
        printf("\nPerdu!:(.\nLe nombre etait %d",nbAtrouver);
    }

}

struct avis*  jeu_devinette(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu,char*email,struct avis* a, int *taille_avis,int choix)
{
    char option[3][50]={"1) Jouer","2) Mettre un avis","3) FIN"}; // voici mon menu principal
    char nom_jeu[50];
    if(choix==0){
        strcpy(nom_jeu,"Jeu de de");
    }else if(choix==1){
        strcpy(nom_jeu,"devinette");
    }else if(choix==2){
        strcpy(nom_jeu,"Roulette russe");
    }else if(choix==3){
        strcpy(nom_jeu,"Pile ou Face");
    } else printf("\nPas d'avis disponible");
    int reponse;
    do
    {
        reponse=menu(&option[0][0],3,50);

        switch(reponse)
        {
            case 1: jouer_devinette(p,taille_membre,j,taille_jeu,email);break; // Pour la connexion/l'inscription des membres, j'ai encoyé la taille par adresse pour que ca soit l'originale pourtant et que ca puisse faire l'enregistrement

            case 2: a=avis_jeu(email,a,taille_avis,nom_jeu);break;// Voir les avis de different jeux


        }
    }
    while(reponse!=3);
    return a;
}

/*struct avis* avis_devinette(char* email, struct avis* p, int* taille_avis)
{
    struct avis tmp,*ancien;
    char note[2], commentaire[500];
    int N;
    printf("\nveuillez mettre une note sur 5: ");
    saisie_controlee(note,2,"012345");
    N = atoi(note);
    printf("\nveuillez mettre un commentaire (sans caractere superflux s'il vous plait): ");
    fgets(commentaire, sizeof(commentaire), stdin);
    commentaire[strcspn(commentaire, "\n")] = '\0'; // Supprimer le caractère de nouvelle ligne
    tmp.note_jeu = N;
    strcpy(tmp.email_membre, email);
    strcpy(tmp.nom_jeu, "devinette");
    strcpy(tmp.avis, commentaire);

    ancien = p;
    p = realloc(p, ((*taille_avis) + 1) * sizeof(struct avis));
    if (p != NULL)
    {
        p[*taille_avis] = tmp;
        (*taille_avis)++;
    }
    else
    {
        printf("Erreur: Échec de l'allocation de mémoire.\n");
        p = ancien; // Revertir à l'ancien pointeur en cas d'échec de realloc
    }
    printf("\n%s, Vous avez une note de %d/5 pour le jeu: %s\nVoici votre commentaire: %s \n_______________________________________________________", p[(*taille_avis) - 1].email_membre, p[(*taille_avis) - 1].note_jeu, p[(*taille_avis) - 1].nom_jeu, p[(*taille_avis) - 1].avis);
    return p;
}*/



void jouer_devinette(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu, char* email)
{
    int nbAtrouver=rand() % 99 + 1,N,i,score;
    printf("\nBIENVENUE DANS LE %s \n\n Un jeu de difficulte %s",j[1].nom,j[1].difficulte_jeu);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nVoici les regles:\n \033[0;31m %s \033[0;92m",j[1].regle);
    printf("\n----------------------------------------------------------------------------------------");
    score=jouer_devinette2(p,taille_membre,nbAtrouver); //ici N n'a pas de valeur !! il n'est d'ailleurs pas utilisé dans cette fonction => enlever ce paramètre
    if(score>0){
    for (i = 0; i < *taille_membre; i++) {
        if (strcmp(p[i].email, email) == 0) {
            p[i].score=p[i].score+score;
            printf("\n%s, vous avez gagne %d points et vous avez actuellement %d points dans votre compte",p[i].prenom,score,p[i].score);
        }
    }
    }
}

int jouer_devinette2(struct membre*p,int *taille_membre,int nombre_a_deviner)
{
    int N,essai=0,score=0;
    char n[3];
    do
    {
        jouer_devinette3(&essai,&score,nombre_a_deviner,n,&N);
    }
    while(N!=nombre_a_deviner && essai<10);
    if(N!=nombre_a_deviner)
    {
        printf("\nVous avez perdu, vous avez epuises vos 10 essais. \nLe nombre etait: %d",nombre_a_deviner);
    }
    return score;

}
void jouer_devinette3(int *essai,int *score,int nombre_a_deviner,char *n,int *N)
{
    printf("\nVous etes a l'essai numero: %d",*essai+1);
    printf("\nEntrez votre chiffre entre 1 a 99: ");
    saisie_controlee(n,3,"0123456789");
    *N=atoi(n);
    *essai=(*essai)+1;
    if(*N<nombre_a_deviner)
    {
        printf("\nvotre nombre est trop petit");
    }
    else if (*N>nombre_a_deviner)
    {
        printf("\nvotre nombre est trop grand");
    }
    else
    {
        printf("\nVous avez gagnes en %d essais",*essai);
        if(*essai!=10){
            *score=(10-*essai)*10;
        } else *score=1;
    }
}

struct avis* jeu_roulette_russe(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu,char*email,struct avis* a, int *taille_avis,int choix)
{
    char option[3][50]={"1) Jouer","2) Mettre un avis","3) FIN"}; // voici mon menu principal
    char nom_jeu[50];
    if(choix==0){
        strcpy(nom_jeu,"Jeu de de");
    }else if(choix==1){
        strcpy(nom_jeu,"devinette");
    }else if(choix==2){
        strcpy(nom_jeu,"Roulette russe");
    }else if(choix==3){
        strcpy(nom_jeu,"Pile ou Face");
    } else printf("\nPas d'avis disponible");
    int reponse;
    do
    {
        reponse=menu(&option[0][0],3,50);

        switch(reponse)
        {
            case 1: jouer_roulette_russe(p,taille_membre,j,taille_jeu,email);break; // Pour la connexion/l'inscription des membres, j'ai encoyé la taille par adresse pour que ca soit l'originale pourtant et que ca puisse faire l'enregistrement

            case 2: a=avis_jeu(email,a,taille_avis,nom_jeu);break;// Voir les avis de different jeux


        }
    }
    while(reponse!=3);
    return a;
}


/*struct avis* avis_roulette_russe(char* email, struct avis* p, int* taille_avis)
{
    struct avis tmp,*ancien;
    char note[2], commentaire[500];
    int N;
    printf("\nveuillez mettre une note sur 5: ");
    saisie_controlee(note,2,"012345");
    N = atoi(note);
    printf("\nveuillez mettre un commentaire (sans caractere superflux s'il vous plait): ");
    fgets(commentaire, sizeof(commentaire), stdin);
    commentaire[strcspn(commentaire, "\n")] = '\0'; // Supprimer le caractère de nouvelle ligne
    tmp.note_jeu = N;
    strcpy(tmp.email_membre, email);
    strcpy(tmp.nom_jeu, "Roulette russe");
    strcpy(tmp.avis, commentaire);

    ancien = p;
    p = realloc(p, ((*taille_avis) + 1) * sizeof(struct avis));
    if (p != NULL)
    {
        p[*taille_avis] = tmp;
        (*taille_avis)++;
    }
    else
    {
        printf("Erreur: Échec de l'allocation de mémoire.\n");
        p = ancien; // Revertir à l'ancien pointeur en cas d'échec de realloc
    }
    printf("\n%s, Vous avez une note de %d/5 pour le jeu: %s\nVoici votre commentaire: %s \n_______________________________________________________", p[(*taille_avis) - 1].email_membre, p[(*taille_avis) - 1].note_jeu, p[(*taille_avis) - 1].nom_jeu, p[(*taille_avis) - 1].avis);
    return p;
}*/


void jouer_roulette_russe(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu, char* email)
{
    int mort=rand() % 6 + 1,N;
    char n[2];
    printf("\nmort=%d",mort);
    printf("\nBIENVENUE DANS LE %s \n\n Un jeu de difficulte %s",j[2].nom,j[2].difficulte_jeu);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nVoici les regles:\n \033[0;31m %s \033[0;92m",j[2].regle);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nEntrez votre chiffre entre 1 a 6: ");
    saisie_controlee(n,2,"123456");
    N=atoi(n);
    jouer_roulette_russe2(p,taille_membre,N,mort,email);
}

void jouer_roulette_russe2(struct membre*p,int *taille_membre,int N,int mort,char*email)
{
    int score,i;
    if(N!=mort)
    {
        printf("\nVous avez r%cussi a survivre! :)",130);
        score=N*10;
    }
    else
    {
        printf("\nMORT!:(.");
        score=N*-10;
    }
    for (i = 0; i < *taille_membre; i++) {
        if (strcmp(p[i].email, email) == 0) {
            p[i].score=p[i].score+score;
            printf("\n%s, vous avez obtenu %d points ce qui vous fait un totale de %d points dans votre compte",p[i].prenom,score,p[i].score);
        }
    }
}

struct avis* jeu_pile_face(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu,char*email,struct avis* a, int *taille_avis,int choix)
{
    char option[3][50]={"1) Jouer","2) Mettre un avis","3) FIN"}; // voici mon menu principal
    char nom_jeu[50];
    if(choix==0){
        strcpy(nom_jeu,"Jeu de de");
    }else if(choix==1){
        strcpy(nom_jeu,"devinette");
    }else if(choix==2){
        strcpy(nom_jeu,"Roulette russe");
    }else if(choix==3){
        strcpy(nom_jeu,"Pile ou Face");
    } else printf("\nPas d'avis disponible");
    int reponse;
    do
    {
        reponse=menu(&option[0][0],3,50);

        switch(reponse)
        {
            case 1: jouer_pile_face(p,taille_membre,j,taille_jeu,email);break; // Pour la connexion/l'inscription des membres, j'ai encoyé la taille par adresse pour que ca soit l'originale pourtant et que ca puisse faire l'enregistrement

            case 2: a=avis_jeu(email,a,taille_avis,nom_jeu);break;// Voir les avis de different jeux


        }
    }
    while(reponse!=3);
    return a;
}

/*struct avis* avis_pile_face(char* email, struct avis* p, int* taille_avis)
{
    struct avis tmp,*ancien;
    char note[2], commentaire[500];
    int N;
    printf("\nveuillez mettre une note sur 5: ");
    saisie_controlee(note,2,"012345");
    N = atoi(note);
    printf("\nveuillez mettre un commentaire (sans caractere superflux s'il vous plait): ");
    fgets(commentaire, sizeof(commentaire), stdin);
    commentaire[strcspn(commentaire, "\n")] = '\0'; // Supprimer le caractère de nouvelle ligne
    tmp.note_jeu = N;
    strcpy(tmp.email_membre, email);
    strcpy(tmp.nom_jeu, "Pile ou Face");
    strcpy(tmp.avis, commentaire);

    ancien = p;
    p = realloc(p, ((*taille_avis) + 1) * sizeof(struct avis));
    if (p != NULL)
    {
        p[*taille_avis] = tmp;
        (*taille_avis)++;
    }
    else
    {
        printf("Erreur: Échec de l'allocation de mémoire.\n");
        p = ancien; // Revertir à l'ancien pointeur en cas d'échec de realloc
    }
    printf("\n%s, Vous avez une note de %d/5 pour le jeu: %s\nVoici votre commentaire: %s\n_______________________________________________________", p[(*taille_avis) - 1].email_membre, p[(*taille_avis) - 1].note_jeu, p[(*taille_avis) - 1].nom_jeu, p[(*taille_avis) - 1].avis);
    return p;
}*/

void jouer_pile_face(struct membre*p, int *taille_membre ,struct jeu *j, int taille_jeu, char* email)
{
    int nbAtrouver=rand() % 2 + 1,N;
    char n[2];
    printf("\nBIENVENUE DANS LE %s \n\n Un jeu de difficulte %s",j[3].nom,j[3].difficulte_jeu);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nVoici les regles:\n \033[0;31m %s \033[0;92m",j[3].regle);
    printf("\n----------------------------------------------------------------------------------------");
    printf("\nEntrez \n1. Pour PILE\n2. Pour FACE: ");
    saisie_controlee(n,2,"12");
    N=atoi(n);
    jouer_pile_face2(p,taille_membre,N,nbAtrouver,email);
}

void jouer_pile_face2(struct membre*p,int *taille_membre,int N,int nbAtrouver,char*email)
{
    int score,i;
    if(N==nbAtrouver)
    {
        printf("\nGagn%c! :)",130);
        score=10;
        for (i = 0; i < *taille_membre; i++) {
            if (strcmp(p[i].email, email) == 0) {
                p[i].score=p[i].score+score;
                printf("\n%s, vous avez gagne %d points et vous avez actuellement %d points dans votre compte",p[i].prenom,score,p[i].score);
            }
        }
    }
    else
    {
        printf("\nPerdu!:(.\nLe nombre etait %d",nbAtrouver);
    }

}

void enregistrement_avis(struct avis*p,int taille)
{
    FILE*f;
    int i;
    f=fopen("temporaire.dat","wb");
    if(f)
    {
        for(i=0;i<taille;i++)
        {
            fwrite(&p[i],sizeof(struct avis),1,f);
        }
        fclose(f);
        remove("avis.dat");
        rename("temporaire.dat","avis.dat");
    }
}

void tri_score(struct avis*p,int taille)
{
    struct avis tmp;
    int flag=1,k=2,i;
    while(flag==1 && k<=taille)
    {
        flag=0;
        for(i=0;i<=taille-k;i++)
        {
            if(p[i].note_jeu>p[i+1].note_jeu)
            {
                tmp=p[i];
                p[i]=p[i+1];
                p[i+1]=tmp;
                flag=1;
            }
        }
        k++;
    }
}

void supprimer_membre(struct membre* membres, int* taille_membres)
{
    int i,flag;
    char email[100];
    flag=recherche_email(membres,taille_membres,email); // fonction pour voir si l'email encodée correspond à celui du fichier qui est repris dans le vecteur
    if(flag>=0){
        for (i = 0; i < *taille_membres; i++)
        {
            if (strcmp(membres[i].email, email) == 0)
            {
                // Membre trouvé, supprimez-le en déplaçant les éléments suivants d'une position vers le haut
                for (int j = i; j < *taille_membres - 1; j++)
                {
                    membres[j] = membres[j + 1];
                }
                (*taille_membres)--; // Réduisez la taille du tableau
                printf("Le membre avec l'email %s a ete supprime.\n", email);
            }
        }

    }else printf("Le membre avec l'email %s n'a pas pu etre trouv%c.\n",email,130);
}








