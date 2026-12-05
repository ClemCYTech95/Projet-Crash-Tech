all: exec

main.o: main.c yearData.h ageData.h
	gcc -c main.c -o main.o

yearData.o: yearData.c yearData.h
	gcc -c yearData.c -o yearData.o

Age_Data.o: ageData.c agedata.h
	gcc -c ageData.c -o ageData.o

exec: main.o yearData.o ageData.o
	gcc main.o yearData.o ageData.o -o crashTech.exe
# Pas besoin de l'extension .exe sous Linux
# gcc main.o yearData.o ageData.o -o crashTech

clean:
	rm -f *.o
	rm -f *.exe
	rm -f crashTech
