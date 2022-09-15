#include "pgm.h"
#include <math.h>
#include <stdlib.h> 
#include "divers.c"

double norme_vec(double x, double y){
    return sqrt( pow(x,2)+pow(y,2));
}

int sign(double x){
    if(x>=0){
        return 1;
    }
    return -1;
}

int voisin(double** im, int x, int y, int nl, int nc, double s_max){
    for (int i = -1; i<2; i++){
        for (int j = 0; j < 2; j++)
        {   
            int indx = x+i;
            int indy = y+j;

            if ( 0>x+i || x+i>nl-1 )
            {
               indx = x;
            }
            if ( y+j<0 || y+j>nc-1){
                indy = y;
            }
            
            if (im[indx][indy] > s_max)
            {
                return 1;
            }
            
        }
        
    }
    return 0;
}


void contourGrad(int ac, char** av){
    unsigned char ** im1=NULL;
    int nb,nl,nc, oldnl,oldnc;



    if (ac < 3) {printf("Usage : %s entree sortie \n",av[0]); exit(1); }
    /* Lecture d'une image pgm dont le nom est passe sur la ligne de commande */
    im1=lectureimagepgm(av[1],&nl,&nc);
    if (im1==NULL)  { puts("Lecture image impossible"); exit(1); }

    double**im3=imuchar2double(im1,nl,nc);
    oldnl=nl; oldnc=nc;


    double M1[3][3];
    for (int j =0; j<3; j++){
        for (int i =0; i<3; i++){
            M1[i][j] = -1 + j;
        }
    }
     //ie M1 = { {-1,0,1}, {-1,0,1}, {-1,0,1}};

    double M2[3][3]; // = { {-1,-1,-1}, {0,0,0}, {1,1,1}};
    for (int j = 0; j<3; j++){
        for (int i =0; i<3; i++){
            M2[j][i] = -1 + j;
        }
    }

 
   
    double **tab_grad_x = alloue_image_double(nl,nc);
    double **tab_grad_y = alloue_image_double(nl,nc);
    double **im2= alloue_image_double(nl,nc);

    /* Calcul du gradient dans im2*/
    double grad_x = 0;
    double grad_y = 0;

    for (int x =0; x<nl; x++){
        for (int y =0; y<nc; y++){
            for (int i =0; i<3; i++){
                for (int j = 0; j<3; j++){
                    int resx = (x+i-1)%nl;
                    if(resx < 0){
                        resx = resx + nl;
                    }
                    int resy = (y+j-1)%nc;
                    if(resy < 0){
                        resy = resy + nc;
                    }
                    grad_x = grad_x + im3[resx][resy]* M1[i][j];
                    grad_y = grad_y + im3[resx][resy]* M2[i][j];
                    
                }
            }
            tab_grad_x[x][y] = grad_x ;
            tab_grad_y[x][y] = grad_y;

            im2[x][y] = grad_x + grad_y;
            grad_x = 0;
            grad_y = 0;
        }
    }


    /* Dectection de contours */
 
    //On veut P1 et P2 pour le point (5,5)
    //boucler sur toute l'image, on obtient nvl image
    double **im4= alloue_image_double(nl,nc);

    /* SEUIL min et max*/
    double s_max = 100;
    double s_min = 90;
    

    for (int x =0; x<nl; x++){
        for (int y =0; y<nc; y++){  
            im4[x][y] = 0;

            if (im2[x][y] !=0){ //si le gradient n'est pas nul
                
                if(sign(tab_grad_x[x][y]) == sign(tab_grad_y[x][y])){

                    int indx = x;
                    if(x == 0 || x == nl -1){
                        indx = nl-1 -x;
                    }
                    int indy = y;
                     if(y == 0 || y == nc -1){
                        indy = nc-1 - y;
                    }                 

                    double P1 = (tab_grad_y[x][y] * norme_vec(tab_grad_x[x][indy],tab_grad_y[x][indy]) + (tab_grad_x[x][y] - tab_grad_y[x][y])*norme_vec(tab_grad_x[indx][y],tab_grad_y[indx][y]))/tab_grad_x[x][y];
                    double P2 = (tab_grad_y[x][y] * norme_vec(tab_grad_x[x][indy],tab_grad_y[x][indy]) + (tab_grad_x[x][y] - tab_grad_y[x][y])*norme_vec(tab_grad_x[indx][y],tab_grad_y[indx][y]))/tab_grad_x[x][y];
                    if( (abs(im2[x][y])>=abs(P1) || abs(im2[x][y])>=abs(P2)) ){
                        if (abs(im2[x][y]) >= s_max)
                        {
                            im4[x][y] = 100;
                        }else if (s_min <abs(im2[x][y]) < s_max & voisin(im2, x,y, nl, nc, s_max) == 1)
                        {
                            im4[x][y] = 100;
                        }
                                    
                    }
                }  
                else{
                    
                    int indx = x;
                    if(x == 0 || x == nl -1){
                        indx = nl-1 -x;
                    }
                    int indy = y;
                     if(y == 0 || y == nc -1){
                        indy = nc-1 - y;
                    }                       
                    double P1 = (tab_grad_y[x][y] * norme_vec(tab_grad_x[x][indy],tab_grad_y[x][indy]) + (tab_grad_x[x][y] - tab_grad_y[x][y])*norme_vec(tab_grad_x[indx][y],tab_grad_y[indx][y]))/tab_grad_x[x][y];
                    double P2 = (tab_grad_y[x][y] * norme_vec(tab_grad_x[x][indy],tab_grad_y[x][indy]) + (tab_grad_x[x][y] - tab_grad_y[x][y])*norme_vec(tab_grad_x[indx][y],tab_grad_y[indx][y]))/tab_grad_x[x][y];
                    if( (abs(im2[x][y])>=abs(P1) || abs(im2[x][y])>=abs(P2)) ){
                        if (abs(im2[x][y]) >= s_max)
                        {
                            im4[x][y] = 100;
                        }else if (s_min <abs(im2[x][y]) < s_max  & voisin(im2, x,y, nl, nc, s_max) == 1)
                        {
                            im4[x][y] = 100;
                        }                    
                    }
                    
                }
            }

        } 
        
    }

    /* Conversion en entier8bits de la partie reelle de la fftinverse, 
      Suppresion des 0 qui ont servi a completer en utilisant la fonction crop
      Sauvegarde au format pgm de cette image qui doit etre identique a 'linverse video 
      car on a realise la suite fftinv(fft(image))*/
    ecritureimagepgm(av[2],crop(imdouble2uchar(im4,nl,nc),0,0,oldnl,oldnc),oldnl,oldnc);
}


main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */
    contourGrad(ac, av);
}