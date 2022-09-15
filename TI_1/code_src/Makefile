CFLAGS=-c -g -std=gnu99
LDFLAGS=-lm

essai1: essai1.o pgm.o
	gcc $^  -o $@ $(LDFLAGS)

essai2: essai2.o pgm.o fft.o
	gcc $^  -o $@ $(LDFLAGS)

filtregaussien: filtregaussien.o pgm.o fft.o
	gcc $^  -o $@ $(LDFLAGS)

detec_contour: detec_contour.o pgm.o fft.o
	gcc $^  -o $@ $(LDFLAGS)

detec_laplacien: detec_laplacien.o pgm.o fft.o
	gcc $^  -o $@ $(LDFLAGS)
	
extrac_laplacien: extrac_laplacien.o pgm.o fft.o
	gcc $^  -o $@ $(LDFLAGS)
		

calcul: calcul.o pgm.o fft.o
	gcc $^  -o $@ $(LDFLAGS)

%.o:%.c
	gcc $(CFLAGS) $<
