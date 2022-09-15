#! /usr/bin/env python

import matplotlib.pyplot as plt

##########formes2g.pgm

X = [0.01,0.5, 1, 2, 3, 5, 8, 10]
eqm = [0.024280, 0.024121, 0.023155, 0.024114, 0.023365, 0.023244, 0.023354, 0.023806]
plt.plot(X, eqm, label= 'Pour le filtre fréquentiel')

eqm = [0.006309, 0.040739, 0.083121, 0.301037, 0.631988, 1.630390, 11.005260, 10.852820]
plt.plot(X, eqm, label= 'Pour le filtre séparable')

eqm = [0.003295, 0.032290, 0.082093, 1.231110, 3.985691, 1.927525, 13.106041, 19.950227]
plt.plot(X, eqm, label= 'Pour le filtre spatial 2D')


plt.title("le temps en fonction de sigma pour l'image 'formes2g.pgm'")
plt.xlabel('Sigma')
plt.ylabel('Temps')
plt.legend()
plt.show()

#########radio1024.pgm

X = [0.01,0.5, 1, 2, 3, 5, 8, 10]
eqm = [0.613215, 0.579107, 0.781821, 2.816799, 2.135163, 0.542942, 0.554246, 0.547372]
plt.plot(X, eqm, label= 'Pour le filtre fréquentiel')

eqm = [0.099426, 3.392072, 2.808558, 13.130774, 22.273954, 61.993099, 145.634826, 224.965262]
plt.plot(X, eqm, label= 'Pour le filtre séparable')

eqm = [0.049523, 0.496782, 5.504351, 14.011525, 28.777880, 77.943108, 194.888804, 299.784963]
plt.plot(X, eqm, label= 'Pour le filtre spatial 2D')


plt.title("le temps en fonction de sigma pour l'image 'radio1024.pgm'")
plt.xlabel('Sigma')
plt.ylabel('Temps')
plt.legend()
plt.show()

