#include "pgm.h"
#include <math.h>
#include <stdlib.h> 
#include <stdbool.h>
#include "divers.c"

double GaussT(double sigma, int N, int M, int u, int v){
    double var = pow( (double)(u-N/2)/N,2) + pow( (double)(v-M/2)/M ,2);
    return exp(-2*pow(M_PI, 2)*pow(sigma,2)*var);
}

/*
calcule le produit TF(I)*TF(G)
*/
void prodFFT(double** im1, double ** im2, int N, int M, double sigma){
    for (int u=0; u<N; u++){
        for (int v=0; v<M; v++){
                im1[u][v] = im1[u][v]*GaussT(sigma, N, M, u, v);
                im2[u][v] = im2[u][v]*GaussT(sigma, N, M, u, v);
        }
    }
}


double** filtreFrequentiel(int ac, char **av, double sigma){
    unsigned char ** im1=NULL;
    int nb,nl,nc, oldnl,oldnc;
    double** im4,** im5, ** im6, ** im7, **im8, **im9,**im10;

    if (ac < 3) {printf("Usage : %s entree sortie \n",av[0]); exit(1); }
    /* Lecture d'une image pgm dont le nom est passe sur la ligne de commande */
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }

    /* Calcul Fourrier im1 */

    double**im3=imuchar2double(im1,nl,nc);
    oldnl=nl; oldnc=nc;
    /*  la fft demande des puissances de 2. On padde avec des 0, mais les dimensions nl et nc changent */ 
    im7=padimdforfft(im3,&nl,&nc);
    /* Creation des images pour les parties reelles et imagianires des fft  */
    im4=alloue_image_double(nl,nc); im5=alloue_image_double(nl,nc); im6=alloue_image_double(nl,nc);
    /* Clacul de la fft de im7,im4, le resultat est im5 et im6 */
    fft(im7,im4,im5,im6,nl,nc);


    double **im12 = alloue_image_double(nl,nc);
    double ** im13 = alloue_image_double(nl,nc);
    fftshift( im5, im6, im12, im13, nl, nc);
    prodFFT(im12, im13, nl, nc, sigma);
    fftshift( im12, im13, im5, im6, nl, nc);

    //On les réinverse ici 
    /* Creation des images pour les parties reelles et imagianires des fft inverses */
    im9=alloue_image_double(nl,nc); im10=alloue_image_double(nl,nc); 

    /* Clacul de la fft inverse de im5,im6 */
    ifft(im5,im6,im9,im10,nl,nc);

    /* Conversion en entier8bits de la partie reelle de la fftinverse, 
      Suppresion des 0 qui ont servi a completer en utilisant la fonction crop
      Sauvegarde au format pgm de cette image qui doit etre identique a 'linverse video 
      car on a realise la suite fftinv(fft(image))*/
    ecritureimagepgm(av[2],crop(imdouble2uchar(im9,nl,nc),0,0,oldnl,oldnc),oldnl,oldnc);

    /* PSNR */
    unsigned char ** im_origin=NULL;
    im_origin=lectureimagepgm("Archive/formes2.pgm",&nl,&nc);
    if (im_origin==NULL)  { puts("Lecture image impossible"); exit(1); }
    double** im_double = imuchar2double(im_origin, nl, nc);

    double mesure = psnr_double( im9, im_double, nl, nc);
    return im9;
}



/* Calcul G(x,y) de l'equation 7 */
double G(int x, int y, double sigma, int n, double **im, int nc, double coeff){
    double g = 0;

    for (int l = -n; l<=n ; l++){
        int res = (y+l)%nc;
        if(res < 0){
            res = res + nc;
        }
        g = g + (exp(-pow((double)l,2) / (2*pow(sigma,2))) / coeff) * im[x][res];
    }
    return g;

}

/* Calcul le filtre R en x,y (equation 8) */
double R(int x, int y, double sigma, int n, double **im, int nl, int nc){
    double coeff = 0;
    double r = 0;
    for (int i = -n; i<=n; i++){
        coeff = coeff + exp(-pow((double)i,2) / (2*pow(sigma,2)));
    }

    for (int j = -n; j<=n; j++){
        int res = (x+j)%nl;
        if(res < 0){
            res = res + nl;
        }
        r = r +(exp(-pow((double)j,2) / (2*pow(sigma,2))) / coeff) * G(res, y, sigma, n, im, nc, coeff);
        //SegFault au bout d'un moment lors du calcul de r, peut etre du au manque de périodisation

    }
    //printf("r = %lf \n ",r);
    return r;
}

/* Convolution par un masque séparable, le filtre est de taille carré */
double** filtreSeparable(int ac, char **av, double sigma, int tailleMasque){

    unsigned char ** im1=NULL;
    int nb,nl,nc, oldnl,oldnc;
    double ** im4,** im5, ** im6, ** im7, **im8, **im9,**im10;

    if (ac < 3) {printf("Usage : %s entree sortie \n",av[0]); exit(1); }
    /* Lecture d'une image pgm dont le nom est passe sur la ligne de commande */
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }

    double**im2=imuchar2double(im1,nl,nc);

    /* 
    *Calcul du filtre séparable, forcément un carré ??
    */
    int n =tailleMasque; //taille du filtre


    im4=alloue_image_double(nl,nc);


    for (int x = 0; x < nl; x++){
        for (int y = 0; y < nc; y++){
            im4[x][y] = R(x,y, sigma, n, im2, nl, nc);
        }
    }

    /* Ecriture de l'image dans un fichier */
    ecritureimagepgm(av[2], imdouble2uchar(im4,nl, nc) , nl, nc);

    //image de base non bruité 
    unsigned char ** im_origin=NULL;
    im_origin=lectureimagepgm("Archive/formes2.pgm",&nl,&nc);
    double** im_double = imuchar2double(im_origin, nl, nc);

    //double mesure = eqm_double( im4, im_double, nl, nc);
    return im4;
}



/* Calcul le numerateur de l'equation en haut de la p6 */
double R2D(int x, int y, int n, int m, double sigma, double ** im, int nl, int nc){
    double r2D = 0;
    for (int i = -n; i<= n; i++){
        for (int j = -m; j<=m; j++){

            int resx = (x+i)%nl;
            if(resx < 0){
                resx = resx + nl;
            }
            int resy = (y+j)%nc;
            if(resy < 0){
                resy = resy + nc;
            }
            r2D = r2D + exp( -( pow((double)i,2)+pow((double)j,2) )/ (2*pow(sigma,2)) ) * im[resx][resy];
        }
    }
    return r2D;
}


double** filtreR2D(int ac, char **av, double sigma, int tailleMasque ){
    unsigned char ** im1=NULL;
    int nb,nl,nc, oldnl,oldnc;
    double ** im4,** im5, ** im6, ** im7, **im8, **im9,**im10;

    if (ac < 3) {printf("Usage : %s entree sortie \n",av[0]); exit(1); }
    /* Lecture d'une image pgm dont le nom est passe sur la ligne de commande */
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }

    double**im2=imuchar2double(im1,nl,nc);


    /* 
    *Calcul avec filtre séparable
    */

    int n = tailleMasque; //taille du filtre
    int m = tailleMasque;

    im4=alloue_image_double(nl,nc);

    double coeff;
    for (int i = -n; i<= n; i++){
        for (int j = -m; j<=m; j++){
            coeff = coeff + exp( -( pow((double)i,2)+pow((double)j,2) )/ (2*pow(sigma,2)));
        }
    }

    for (int x =0; x<nl; x++){
        for (int y =0; y<nc; y++){
            im4[x][y] = R2D(x,y, n, m, sigma, im2, nl, nc)/coeff;
        }
    }

    /* Ecriture de l'image dans un fichier */
    ecritureimagepgm(av[2], imdouble2uchar(im4,nl, nc) , nl, nc);

    //image de base non bruité 
    unsigned char ** im_origin=NULL;
    im_origin=lectureimagepgm("Archive/formes2.pgm",&nl,&nc);
    double** im_double = imuchar2double(im_origin, nl, nc);

    //double mesure = eqm_double( im4, im_double, nl, nc);
    return im4;
}


int main (int ac, char **av) {   //av[1] contient le nom de l'image, av[2] le nom du resultat .
    
    //Pour effectuer le filtre FFT frequentiel :
    filtreFrequentiel(ac, av, 2);
    
    //Pour effectuer le filtre Spatial 2D :
    //filtreR2D(ac, av, 5, 10);

    //Pour effectuer le filtre Spatial Separable:
    //filtreSeparable(ac, av, 2, 4);
    
    return 0;
}