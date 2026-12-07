OBJ = main.o apc.o addition.o subtraction.o multiplication.o division.o

a.out: $(OBJ)
	gcc -o a.out $(OBJ)

main.o: main.c apc.h
	gcc -c main.c

apc.o: apc.c apc.h
	gcc -c apc.c

addition.o: addition.c apc.h
	gcc -c addition.c

subtraction.o: subtraction.c apc.h
	gcc -c subtraction.c

multiplication.o: multiplication.c apc.h
	gcc -c multiplication.c

division.o: division.c apc.h
	gcc -c division.c

clean:
	rm -f *.o a.out
