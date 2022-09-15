Le but de ce projet est de mettre en place et comparer ces techniques de lissages non linéaires.

## Comment compiler et executer le code?

En se mettant dans le dossier 'code_src', puis :

Pour la partie Estimation de bruit :
```
$ make Esimt_bruit
$ ./Esimt_bruit Archive/formes2g.pgm image
```

Pour tester les trois filtres:

- Pour le Filtre médian :
```
$ make filtre_median
$ ./filtre_median Archive/formes2g.pgm image
```

- Pour le Filtre adaptatif récursif :
```
$ make filtre_recursif
$ ./filtre_recursif Archive/formes2.pgm image
```

- Pour le filtre avec Méthodes à base de patch; moyenne non locale :
```
$ make filtre_means
$ ./filtre_means Archive/formes2.pgm image
```
