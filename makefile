CC=g++
CPPFLAGS= -Wall -g -std=c++11

all: app

app: app.o Student.o StudentTree.o
#	g++ app.o Student.o StudentTree.o -o app

Student.o: Student.h

StudentTree.o: Student.h StudentTree.h

app.o: Student.h StudentTree.h

.PHONY: clean

clean:
	rm -f app
	rm -f *.o
