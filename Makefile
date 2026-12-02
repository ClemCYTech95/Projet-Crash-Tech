all: exec

main.o: crashTech.c yearData.h
	gcc -c crashTech.c -o crashTech.o

yearData.o: yearData.c yearData.h
	gcc -c yearData.c -o yearData.o

exec: crashTech.o yearData.o
	gcc crashTech.o yearData.o -o crashTech.exe

clean:
	rm -f *.o
	rm crashTech.exe
