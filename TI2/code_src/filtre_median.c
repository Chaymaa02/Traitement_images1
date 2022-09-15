#include <stdlib.h> 
#include <math.h>
#include <stdio.h>
#include "divers.c"
#include "pgm.h"


void init_tab_val(int* tab_val, double** im2, int n, int index_ligne){
    for(int i =0; i<2*n+1;i++){
        for (int j = 0; j < 2*n+1; j++)
        {
            tab_val[i+j*(2*n+1)] = (int) im2[i+index_ligne][j];
        }   
    }
}


void translation(int* tab_val, int* tab_freq, int n, double**im2, int new_colonne, int index_ligne){
    //maj1 histo
    for (int i = 0; i < 2*n+1; i++)
    {
        tab_freq[tab_val[i]]--;
    }

    //translation
    for (int i = 0; i < (2*n+1)*(2*n+1) - 2*n+1; i++)
    {
        tab_val[i] = tab_val[i+2*n+1];
    }

    //ajout des nouvelles valeurs
    for(int i =0; i<2*n+1;i++){
        tab_val[(2*n+1)*(2*n+1)-1-2*n + i ] = (int) im2[i+index_ligne][2*n+new_colonne];
    }

    //maj2 histo
    for (int i = (2*n+1)*(2*n+1)-1-2*n; i < (2*n+1)*(2*n+1); i++)
    {
        int valeur = tab_val[i];
        tab_freq[valeur]++;
    }

}

void init_histo(int* tab_freq){
    for (int i = 0; i < 256; i++)
    {
        tab_freq[i] = 0;
    }
    
}

int calc_mediane(int* tab_freq, int n){
    int compteur = 0;
    for (int i = 0; i < 256; i++)
    {    
        compteur += tab_freq[i];
        if (compteur > (2*n+1)*(2*n+1)/2){
            return i;
        }
    }
    return 0;
}

int main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */

    unsigned char ** im1=NULL;
    int nb,nl,nc, oldnl,oldnc;

    
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }
    //image en double
    double**im2=imuchar2double(im1,nl,nc);

    clock_t debut,fin;
    double time;
    debut=clock();

    int n = 5; 
    double** imfiltree=alloue_image_double(nl,nc);

    int tab_val[(2*n+1)*(2*n+1)];
    int tab_freq[256]; //notre histogramme

    int new_colonne=1; //indice de la nouvelle colonne qu'on prend
    int index_ligne=0;

    int mediane;
    for (int i = n; i < nl - n; i++){ //nl - n

        init_histo(tab_freq);
        init_tab_val(tab_val, im2, n, index_ligne);
        

        /* Création intiale de l'histogramme */
        for (int k = 0; k < (2*n+1)*(2*n+1); k++)
        {
            int val = tab_val[k];
            tab_freq[val]++;
        }
        mediane = calc_mediane(tab_freq, n);
        imfiltree[i][n] = (double) mediane;



        for (int j = n+1; j < nc - n; j++){ //j < nc-n
            translation(tab_val, tab_freq, n, im2, new_colonne, index_ligne);
            new_colonne++;

            mediane = calc_mediane(tab_freq, n);
            imfiltree[i][j] = (double) mediane;  

        }
        new_colonne = 1;
        index_ligne++;

    }
    fin = clock();
    time = (double)(fin - debut) / CLOCKS_PER_SEC;

    unsigned char ** im_origin=NULL;
    im_origin=lectureimagepgm("Archive/formes2.pgm",&nl,&nc);
    double** im_double = imuchar2double(im_origin, nl, nc);

    printf("n = %d\n",n);
    printf("time : %f\n", time);
    printf("psnr : %f\n", psnr_double(im_double, imfiltree,nl, nc));
    /* Ecriture de l'image dans un fichier */
    ecritureimagepgm(av[2], imdouble2uchar(imfiltree,nl, nc) , nl, nc);

    return 0;
}
