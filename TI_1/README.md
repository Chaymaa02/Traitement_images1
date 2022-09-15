Le but de ce projet est d’utiliser des convolutions afin de traiter des images bruitées.
Il est composé de deux parties : la première étant le lissage des images avec un filtrage
linéaire et la deuxième étant la détection de contours.

Ce projet a été réalisé dans le cadre du cours 'Traitement d'image' à l'école Grenoble-INP Ensimag.

## Comment compiler et executer le code?

En se mettant dans le dossier 'code_src', puis :
Pour la partie Lissage linéaire :

C'est dans la fonction 'main' dans le fichier 'filtregaussien.c', où vous devez décommenter la ligne qui fait appelle de la fonction lié à chaque filtre.
Dans le terminal tapez la première commande pour compiler et la deuxième pour executer sur l'image formes2g.pgm.
```
$ make filtregaussien
$ ./filtregaussien Archive/formes2g.pgm lissage2g
```
Le deuxième argument 'lissage2g' est le nom de l'image résultat obtenue 

Pour la partie détection des contours:

- Pour la détection du contours avec le Gradient :
```
$ make detec_contour
$ ./detec_contour Archive/formes2g.pgm image
```

- Pour la détection du contours avec le Laplacien :
```
$ make detec_laplacien
$ ./detec_laplacien Archive/formes2.pgm image
```

- Pour l'extraction du contours avec le Laplacien :
```
$ make extrac_laplacien
$ ./extrac_laplacien Archive/formes2.pgm image
```
