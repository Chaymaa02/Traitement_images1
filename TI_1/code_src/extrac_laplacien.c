#include "pgm.h"
#include <math.h>
#include <stdlib.h> 
#include <stdbool.h>
#include "divers.c"

/*
Extraction des contours par Laplacien avec passage par 0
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
    return im1;
}

void extraction_contours(int ac, char **av, double sigma){
    unsigned char ** im=NULL;
    int nl, nc;
    double **image = laplacien_FFT(ac, av, sigma);
    im=lectureimagepgm(av[1],&nl,&nc);
    double ** res=alloue_image_double(nl,nc);
    bool pass1;
    bool pass2;
    for (int i=1; i<nl-1; i++){
        for (int j=1; j<nc-1; j++){
            
            pass1 = (image[i][j]>0 && image[i+1][j]<=0) || (image[i][j]>0 && image[i][j+1]<=0);
            pass2 = (image[i][j]<=0 && image[i+1][j]>0) || (image[i][j]<=0 && image[i][j+1]>0);
            if(pass1 || pass2){
                res[i][j]= image[i][j];
                res[i+1][j]= image[i+1][j];
                res[i][j+1]= image[i][j+1];
            }
            
        }
    }
    ecritureimagepgm(av[2],crop(imdouble2uchar(res,nl,nc),0,0,nl,nc),nl,nc);
}

int main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */
    extraction_contours(ac, av, 1);
    return 0;
}