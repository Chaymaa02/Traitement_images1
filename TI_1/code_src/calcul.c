#include "filtregaussien.c"
#include <time.h>


int main (int ac, char **av) {  /* av[1] contient le nom de l'image, av[2] le nom du resultat . */
    /*
    // calcul d'EQM
    double mesure;
    for (int i =1; i<=30; i++){
            mesure = eqm_double(filtreR2D(ac, av, 5, i), filtreFrequentiel(ac, av, 5), 256, 256);
            printf("%f, ", mesure);
    }
    printf("\n");
    */

    double sigma[] = {0.01,0.5, 1, 2, 3, 5, 8, 10};

    printf("frequentiel");
    for (int i=0; i<8 ; i++){
        clock_t debut,fin;
        double time;
        debut=clock();
        double** im = filtreFrequentiel(ac, av, sigma[i]);
        fin = clock();
        time = (double)(fin - debut) / CLOCKS_PER_SEC;
        printf("%f, ", time);
    }
    printf("\n");
    int taille;
    printf("separable");
    for (int i=0; i<8 ; i++){
        clock_t debut,fin;
        double time;
        debut=clock();
        taille = (int) 2*sigma[i];
        filtreSeparable(ac, av, sigma[i], taille);
        fin = clock();
        time = (double)(fin - debut) / CLOCKS_PER_SEC;
        printf("%f, ", time);
    }
    printf("\n");
    printf("2D");
    for (int i=0; i<8 ; i++){
        clock_t debut,fin;
        double time;
        debut=clock();
        taille = (int) 2*sigma[i];
        filtreR2D(ac, av, sigma[i], taille);
        fin = clock();
        time = (double)(fin - debut) / CLOCKS_PER_SEC;
        printf("%f, ", time);
    }
    printf("\n");

    return 0;
}