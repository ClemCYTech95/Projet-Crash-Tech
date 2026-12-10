all: exec

main.o: main.c yearData.h ageData.h
	gcc -c main.c -o main.o
# Attenion tabulation
yearData.o: yearData.c yearData.h
	gcc -c yearData.c -o yearData.o

ageData.o: ageData.c ageData.h
	gcc -c ageData.c -o ageData.o

crashData.o: crashData.c crashData.h
	gcc -c crashData.c -o crashData.o

# exec: main.o yearData.o ageData.o 
exec: main.o yearData.o ageData.o crashData.o
#	gcc main.o yearData.o ageData.o -o crashTech.exe
	gcc main.o yearData.o ageData.o crashData.o -o crashTech.exe
# Pas besoin de l'extension .exe sous Linux
#   gcc main.o yearData.o ageData.o crashData.o -o crashTech

clean:
	rm -f *.o
	rm -f *.exe
	rm -f crashTech
