CFLAGS=-c -g -std=gnu99
LDFLAGS=-lm

		
EstimBruit: EstimBruit.o pgm.o 
	gcc $^  -o $@ $(LDFLAGS)
	
filtre_median: filtre_median.o pgm.o 
	gcc $^  -o $@ $(LDFLAGS)

filtre_recursif: filtre_recursif.o pgm.o 
	gcc $^  -o $@ $(LDFLAGS)
	
filtre_means: filtre_means.o pgm.o 
	gcc $^  -o $@ $(LDFLAGS)
	
%.o:%.c
	gcc $(CFLAGS) $<
