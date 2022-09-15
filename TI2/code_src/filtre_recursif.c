#include <stdlib.h> 
#include <math.h>
#include <stdio.h>
#include "pgm.h"
#include "divers.c"
#include <time.h>


void S_next(double **S_0, double ** S_1,  int nl, int nc, double k){
    for (int x = 0; x < nl; x++){
        for (int y = 0; y < nc; y++){
            double sum_S=0, sum_W=0, w_t=0;
            for (int i =-1; i<=1; i++){
                for (int j =-1; j<=1; j++){
                    double d1 = pow(S_0[(x+i+1+nl)%nl][(y+j+nc)%nc]-S_0[(x+i-1+nl)%nl][(y+j+nc)%nc],2);
                    double d2 = pow(S_0[(x+i+nl)%nl][(y+j+1+nc)%nc]-S_0[(x+i+nl)%nl][(y+j-1+nc)%nc],2);
                    w_t = exp(-(d1+d2)/(2*k*k));
                    sum_W += w_t;
                    sum_S += w_t * S_0[(x+i+nl)%nl][(y+j+nc)%nc];
                }
            }
            S_1[x][y] = sum_S / sum_W;
        }
    }
}



void filtre_recursif(double **S_0, double** S_1, int nl, int nc, int nb_iteration, double k){
    for (int i =0; i<=nb_iteration; i++){
        S_next(S_0, S_1, nl, nc, k);
        S_0 = S_1;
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
    int nb_iteration = 100;
    double k = 15;

    imfiltree=alloue_image_double(nl,nc);

    unsigned char ** im_origin=NULL;
    im_origin=lectureimagepgm("Archive/formes2.pgm",&nl,&nc);
    double** im_double = imuchar2double(im_origin, nl, nc);

    clock_t debut,fin;
    double time;
    debut=clock();
    // Appliquer le filtre
    filtre_recursif(im2,imfiltree, nl, nc, nb_iteration, k);
    fin = clock();
    time = (double)(fin - debut) / CLOCKS_PER_SEC;
    printf("time : %f\n", time);
    printf("psnr : %f\n", psnr_double(im_double, imfiltree,nl, nc));

    // for(int k =1; k<=50; k+=7){
    //     filtre_recursif(im2,imfiltree, nl, nc, nb_iteration, k);
    //     printf("%f, ", psnr_double(im_double, imfiltree,nl, nc));
    // }
    // printf("\n");

    unsigned char **im_final = imdouble2uchar(imfiltree, nl, nc);
    ecritureimagepgm(av[2],im_final,nl,nc);
    libere_image(im1);


    return 0;
}
