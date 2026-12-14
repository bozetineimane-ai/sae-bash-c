
biblio.o: biblio.c biblio.h 
	gcc -c biblio.c

libbiblio.a: biblio.o
	ar rcs libbiblio.a biblio.o

cipher: cipher.c libbiblio.a biblio.h
	gcc cipher.c -L. -lbiblio -o cipher 

decipher: decipher.c libbiblio.a biblio.h
	gcc decipher.c -L. -lbiblio -o decipher

findkey: findkey.c libbiblio.a biblio.h
	gcc findkey.c -L. -lbiblio -o findkey

prg: libbiblio.a cipher decipher findkey
clean:
	rm -f cipher decipher findkey biblio.o libbiblio.a
