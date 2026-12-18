flags := -O2 -Wall -Wextra

jrnl: src/huff.c src/encr.c src/jrnl.c src/main.c
	gcc $(flags) src/huff.c src/encr.c src/jrnl.c src/main.c -o jrnl 

clean:
	rm *.jrnl jrnl
