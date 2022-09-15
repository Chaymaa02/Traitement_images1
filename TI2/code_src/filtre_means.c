#include <stdlib.h> 
#include <math.h>
#include <stdio.h>
#include "pgm.h"
#include "divers.c"
#include <time.h>



double max(double x, double y){
    return (x >= y ) ? x : y;
}


void filtre_means(double** im, double** imfiltree, int nl, int nc, int t, int r, double sigma, double h){
    double sum_poids = 0;
    double sum_poids_im = 0;
    //pour tous les pixels p=(X,Y) de l'image 
    for (int X = 0; X < nl; X++){
        for (int Y = 0; Y < nc; Y++){
            sum_poids = 0;
            sum_poids_im = 0;
            //pour tous les pixels q=(x,y) de Rt
            for (int x = -t; x <=t; x++){
                for (int y = -t; y <=t; y++){
                    //calcul de d2(P, Q)
                    double d2 = 0;
                    for(int i=-r; i<=r; i++){
                        for(int j=-r; j<=r; j++){
                            d2 += pow(im[(x+X+i+nl)%nl][(y+Y+j+nc)%nc]-im[(X+i+nl)%nl][(Y+j+nc)%nc], 2);
                        }
                    }
                    d2 /= pow(2*r+1, 2);
                    //calcul du poids w(p, q)
                    double w = exp(-max(d2-2*sigma*sigma, 0)/(h*h));
                    //mise à jour des sommes
                    sum_poids += w;
                    sum_poids_im += w*im[(x+X+nl)%nl][(y+Y+nc)%nc];
                }
            }
            imfiltree[X][Y] = sum_poids_im / sum_poids;    
        }
    }    
}

int main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */

    unsigned char ** im1=NULL;
    int nl,nc;
    double **imfiltree;

    
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }
    //image en double
    double**im2=imuchar2double(im1,nl,nc);

    //PARAMETRES :
    int t = 21;
    int r = 3;
    double sigma = 30;
    double h = 0.4 * sigma;

    imfiltree=alloue_image_double(nl,nc);
    clock_t debut,fin;
    double time;
    debut=clock();
    // Appliquer le filtre
    filtre_means(im2, imfiltree, nl, nc, t, r, sigma, h);
    fin = clock();
    time = (double)(fin - debut) / CLOCKS_PER_SEC;


    unsigned char ** im_origin=NULL;
    im_origin=lectureimagepgm("Archive/formes2.pgm",&nl,&nc);
    double** im_double = imuchar2double(im_origin, nl, nc);

    printf("time : %f\n", time);
    printf("psnr : %f\n", psnr_double(im_double, imfiltree,nl, nc));


    // for(int sigma =1; sigma<=30; sigma+=5){
    //     h = 0.4 * sigma;
    //     filtre_means(im2, imfiltree, nl, nc, t, r, sigma, h);
    //     printf("%f, ", psnr_double(im_double, imfiltree,nl, nc));
    // }
    // printf("\n");


    unsigned char **im_final = imdouble2uchar(imfiltree, nl, nc);
    ecritureimagepgm(av[2],im_final,nl,nc);
    libere_image(im1);


    return 0;
}
