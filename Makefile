
all: exec

main.o: main.c main.h
  gcc -c main.c -o main.o

grille.o: grille.c main.h
  gcc -c grille.c -o grille.o

jeu.o: jeu.c main.
  gcc -c jeu.c -o jeu.o

exec: main.o grille.o jeu.o
  gcc grille.o main.o jeu.o -o exec

clean:
      rm -f *.o
      rm exec



make pour compiler 
.\exec pour tout éxécuter 
  
