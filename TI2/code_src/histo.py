#! /usr/bin/env python3

import matplotlib.pyplot as plt
from numpy import indices
import sys

file = open(sys.argv[1], 'r')
string = file.read()
liste = list(map(float, string.split()))

liste.sort()

indice = int(len(liste)*.5/100)

print(liste[indice]*1.13)

plt.hist(liste)
plt.show()



