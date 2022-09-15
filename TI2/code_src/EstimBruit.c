#include <stdlib.h> 
#include <math.h>
#include <stdio.h>
#include "divers.c"
#include "pgm.h"


double conv(double** im, double filtre[3][3], int nl, int nc, int x, int y){
    double resultat = 0;
    for( int i = -1; i<2; i++){//ligne
        for (int j = -1; j < 2; j++)
        {
            int resx = (x+i+1)%nl;
            if(resx < 0){
                resx = resx + nl;
            }
            int resy = (y+j+1)%nc;
            if(resy < 0){
                resy = resy + nc;
            }
            resultat = resultat + filtre[i+1][j+1] * im[resx][resy];
        }
    } 
    return resultat;
}


double** convolution2D(double** im, double** filtre, double** res, int nl, int nc){
    for (int x = 0; x < nl; x++){
        for (int y = 0; y < nc; y++)
        {
            res[x][y] = conv(im, filtre, nl, nc,x, y);
        }
    }
    return res;
}


double ecart_type(double** image, int x, int y, int t, int nl, int nc){

    //calcul de la moyen arithmetique
    double moyenne = 0;
    int effectif = 0;
    
    for(int i =x-t; i<x+t+1 ; i++){
        for (int j = y-t; j < y+t+1; j++)
        {
            if (i  < nl && i>=0 && j<nc && j>=0)  //si on est dans l'image
            {
                moyenne = moyenne + image[i][j];
                effectif++;
            }
        }
    }

    moyenne = moyenne / effectif;

    //somme carre de l'ecart à la moyenne
    double somme = 0;
    
    for(int i =x-t; i<x+t+1 ; i++){
        for (int j = y-t; j < y+t+1; j++)
        {
            if (i  < nl && i>=0 && j<nc && j>=0)  //si on est dans l'image
            {
                somme = somme + pow(moyenne - image[i][j],2);
            }
        }
    }
    somme = somme / effectif;
    

    // racine carre de ca
    return pow(somme,0.5);
}


main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */

    unsigned char ** im1=NULL;
    int nb,nl,nc, oldnl,oldnc;
    double **imfiltree;

    
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }
    //image en double
    double**im2=imuchar2double(im1,nl,nc);
    

    
    double filtre[3][3] = { {0,-1./5.,0}, {-1./5,1.,-1./5.}, {0,-1./5.,0} } ;


    //PARAMETRES :
    int t = 10;
    double p = 0.5;

    
    imfiltree=alloue_image_double(nl,nc);

    // Convolution de im2 par filtre dans im3
    imfiltree = convolution2D(im2,filtre,imfiltree, nl, nc);

    
    for (int x = 0; x < nl; x++){
        for (int y = 0; y < nc; y++)
        {
            double ecart = ecart_type(imfiltree, x, y, t, nl, nc); //ecart type pour un bloc (2t+1)*(2t+1) centree sur pixel
            printf("%f ", ecart);
        }
        
    }
    
    /*
    Rediriger les resultat vers ecart-type.txt avec le terminal, faire l'histogramme avec python

    */
    printf("\n");

    return 0;
}