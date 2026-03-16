#Auther: Latiful Kabir
#EDITED BY MARIE BLATNIK FOR HER OWN NEFARIOUS PURPOSES
#Makefile for Flux Gate Driver
#Date:09.08.14

CXX=g++
CFLAGS=-c 
LDFLAGS= -lncurses
SOURCES=$(wildcard src/*.cpp)
OBJECTS=$(SOURCES:.cpp=.o)
EXECUTABLE=TakeMapData
all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	       $(CXX)  $(OBJECTS) $(LDFLAGS) -o $@ $^
%.o:%.cpp
	$(CXX) $(CFLAGS)  $< $(LDFLAGS) -o $@ $^

clear:
	rm -f src/*.o

clean:
	rm -f src/*.o $(EXECUTABLE)

