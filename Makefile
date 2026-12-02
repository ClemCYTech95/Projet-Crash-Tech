all: exec

main.o: main.c yearData.h Age_Data.h
	gcc -c main.c -o main.o

yearData.o: yearData.c yearData.h
	gcc -c yearData.c -o yearData.o

Age_Data.o: Age_Data.c Age_Data.h
	gcc -c Age_Data.c -o Age_Data.o

exec: main.o yearData.o Age_Data.o
	gcc main.o yearData.o Age_Data.o -o crashTech.exe
# Pas besoin de l'extension .exe sous Linux

clean:
	rm -f *.o
	rm -f *.exe
