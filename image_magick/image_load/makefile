#Edit here if needed
PROG=magick_load_example
####################

CC=g++
CPPPLAGS+=-Wall -Werror -g
CPPFLAGS+=-I/usr/include
CPPFLAGS+=-L/usr/lib
CPPFLAGS+=$(shell Magick-config --cppflags --cxxflags) 
LDFLAGS=$(shell Magick-config --ldflags --libs) -lGL -lGLU -lglut -lXmu
#LDFLAGS+= -lGL -lGLU -lglut -lXmu

SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

default: all

#Edit here if needed
$(PROG):$(OBJECTS)
	$(CC) $(LDFLAGS) -o $(PROG) $(OBJECTS) 
####################

all:	$(PROG)
clean:
	rm -f $(PROG) $(OBJECTS) *~
%.o:	%.C
	$(CC) $(CPPFLAGS) -o $@ -c $<
