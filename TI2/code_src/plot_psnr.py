#! /usr/bin/env python

from cProfile import label
import matplotlib.pyplot as plt

#Median pour l'image formes2bb20.pgm
k = [1,5, 10, 15,20, 30]
psnr = [20.899101, 17.448007, 15.268654, 13.862619, 12.826063, 11.580371]
time = [0.033976, 0.059148, 0.111357, 0.179440, 0.266111, 0.446096 ]
plt.plot(k,psnr, label="psnr")
plt.plot(k, time, label = "time")
plt.title('Evolution du PSNR pour un filtre median en fonction de la taille du filtre')
plt.xlabel('n')
plt.ylabel('PSNR')
plt.legend()
plt.show()



#Recursif pour l'image formes2bb20.pgm
k = [i for i in range(7, 51, 7)]
psnr = [29.775166, 31.492390, 26.476387, 25.598071, 25.550739, 25.528655, 25.515888]
plt.plot(k,psnr)
plt.title('Evolution du PSNR pour un bruit Gaussien en fonction du paramètre k')
plt.xlabel('k')
plt.ylabel('PSNR')
plt.legend()
plt.show()

#Means pour l'image formes2bb20.pgm
k = [i for i in range(1, 31, 5)]
#psnr = [1000, 1000, 54.028567, 24.907322, 22.533643, 22.157091] 
psnr = [18.459814, 18.459814, 18.459814, 18.470654,21.752694, 29.612579]
plt.plot(k,psnr)
plt.title('Evolution du PSNR pour un bruit Gaussien en fonction de sigma')
plt.xlabel('sigma')
plt.ylabel('PSNR')
plt.legend()
plt.show()
