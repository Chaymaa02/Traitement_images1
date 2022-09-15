#! /usr/bin/env python

import matplotlib.pyplot as plt

X = [0.001,0.2,0.5,0.8,1,2,3,4,5,6,7,8,9,10]

#Gaussien
Sigma_faible = [30.855306, 31.044561, 32.106357, 32.432950, 32.405470, 31.550682, 30.503656, 29.566983, 28.754061, 28.045400, 27.418097, 26.863158, 26.362678, 25.900180]
Sigma_fort =[11.990392, 13.015347, 17.046064, 20.695546, 22.435734, 26.876364, 28.061074, 28.083395, 27.723505, 27.255712, 26.772237, 26.307323, 25.867383, 25.454813]
print("max psnr = ", max(Sigma_faible), "\n max fort = ", max(Sigma_fort))
plt.plot(X, Sigma_faible, label='niveau faible')
plt.plot(X, Sigma_fort, label='niveau fort')
plt.title('Evolution du PSNR pour un bruit Gaussien')
plt.xlabel('Sigma')
plt.ylabel('PSNR')
plt.legend()
plt.show()

#poisson
Sigma_faible = [26.719416, 27.324970, 29.878868, 31.303245, 31.647202, 31.377788, 30.433491, 29.524338, 28.720997, 28.015474, 27.394213, 26.835459, 26.337074, 25.876582]
Sigma_fort =[26.708498, 27.319580, 29.883676, 31.326157, 31.675571, 31.386595, 30.448560, 29.540201, 28.734000, 28.030965, 27.407291, 26.853401, 26.351294, 25.889269]
i = Sigma_faible.index(max(Sigma_faible))
print("sigma = ", X[i])
print("max psnr = ", max(Sigma_faible), "\n max fort = ", max(Sigma_fort))
plt.plot(X, Sigma_faible, label='niveau faible')
plt.plot(X, Sigma_fort, label='niveau fort')
plt.title('Evolution du PSNR pour un bruit poissonien')
plt.xlabel('Sigma')
plt.ylabel('PSNR')
plt.legend()
plt.show()

#speeckle
Sigma_faible = [32.640027, 32.643646, 32.798815, 32.724388, 32.585765, 31.565566, 30.501124, 29.568442, 28.753233, 28.044283, 27.414117, 26.862063, 26.360245, 25.900272]
Sigma_fort =[18.602890, 19.539422, 23.353789, 26.539015, 27.880784, 30.166359, 29.972795, 29.331192, 28.641191, 27.995315, 27.405508, 26.868902, 26.379808, 25.927157]
print("max psnr = ", max(Sigma_faible), "\n max fort = ", max(Sigma_fort))
plt.plot(X, Sigma_faible, label='niveau faible')
plt.plot(X, Sigma_fort, label='niveau fort')
plt.title('Evolution du PSNR pour un bruit de type speeckle')
plt.xlabel('Sigma')
plt.ylabel('PSNR')
plt.legend()
plt.show()

#poivre et sel
Sigma_faible = [18.660872, 19.661870, 23.416367, 26.505565, 27.785718, 29.859743, 29.602289, 28.942824, 28.254481, 27.612760, 27.032345, 26.507179, 26.029562, 25.592907]
Sigma_fort =[11.151836, 12.174439, 16.090175, 19.495694, 21.029712, 24.499454, 25.351328, 25.436351, 25.249623, 24.974124, 24.674035, 24.375304, 24.088230, 23.812051]
print("max psnr = ", max(Sigma_faible), "\n max fort = ", max(Sigma_fort))
plt.plot(X, Sigma_faible, label='niveau faible')
plt.plot(X, Sigma_fort, label='niveau fort')
plt.title('Evolution du PSNR pour un bruit de type poivre et sel')
plt.xlabel('Sigma')
plt.ylabel('PSNR')
plt.legend()
plt.show()
