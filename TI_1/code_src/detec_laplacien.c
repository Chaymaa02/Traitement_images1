#include "pgm.h"
#include <math.h>
#include <stdlib.h> 
#include <stdbool.h>
#include "divers.c"

/*
Détection des contours par le calcul du Laplacien par FFT
*/
double ** laplacien_FFT(int ac, char **av, double sigma){
    //récupérer l'image 
    unsigned char ** im=NULL;
    double **im1, ** im2, **im3, **im4, **im5, **im6;
    int nl,nc, oldnl, oldnc;
    if (ac < 3) {printf("Usage : %s entree sortie \n",av[0]); exit(1); }
    im=lectureimagepgm(av[1],&nl,&nc);
    if (im==NULL)  { puts("Lecture image impossible"); exit(1); }
    double ** imm=imuchar2double(im,nl,nc);
    oldnl=nl; oldnc=nc;
    //calcul de la FFT de l'image im
    im1=padimdforfft(imm,&nl,&nc);
    im2=alloue_image_double(nl,nc); im3=alloue_image_double(nl,nc); im4=alloue_image_double(nl,nc);
    fft(im1,im2,im3,im4,nl,nc);
    fftshift(im3, im4, im1, im2, nl, nc);
    //calcul du produit FFT(im)xTF(filtre passe bande)
    double TF_filtre = 0;
    double s =0;
    for (int u=0; u<nl; u++){
        for (int v=0; v<nc; v++){
                s = -2*pow(M_PI,2)* pow((u-nl/2.0)/nl, 2)+pow((v-nc/2.0)/nc, 2);
                TF_filtre = 2*s*exp(s*pow(sigma, 2));
                im1[u][v] = im1[u][v]*TF_filtre;
                im2[u][v] = im2[u][v]*TF_filtre;
        }
    }
    //calcule de FFT inverse du produit
    fftshift(im1, im2, im3, im4, nl, nc);
    ifft(im3,im4,im1,im2,nl,nc);
    // produire l'image finale
    ecritureimagepgm(av[2],crop(imdouble2uchar(im1,nl,nc),0,0,oldnl,oldnc),oldnl,oldnc);
    return im1;
}

int main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */
    laplacien_FFT(ac, av, 1);
    return 0;
}