# This Makefile can be used with GNU Make or BSD Make.

LIB=librudraksh-kem-poly64_clean.a
HEADERS=api.h cbd.h indcpa.h kem.h ntt.h params.h poly.h polyvec.h randombytes.h reduce.h symmetric.h verify.h
OBJECTS=cbd.o indcpa.o kem.o ntt.o poly.o polyvec.o randombytes.o reduce.o symmetric-ascon.o verify.o

CFLAGS=-O3 -Wall -Wextra -Wpedantic -Werror -Wmissing-prototypes -Wredundant-decls -std=c99 $(EXTRAFLAGS)

all: $(LIB)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

$(LIB): $(OBJECTS)
	$(AR) -r $@ $(OBJECTS)

test: test_rudraksh
	./test_rudraksh

test_rudraksh: test_rudraksh.o $(LIB)
	$(CC) $(CFLAGS) -o $@ test_rudraksh.o $(LIB)

clean:
	$(RM) $(OBJECTS)
	$(RM) $(LIB)
	$(RM) test_rudraksh.o test_rudraksh
