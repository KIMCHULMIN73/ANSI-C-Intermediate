default: all

all:
	gcc -o  ./output/fcopy  fcopy.c  usrlib.c
	gcc -o  ./output/namecard  namecard.c  usrlib.c

run:
	./

clean:
	rm ./output/fcopy
	rm ./output/namecard
