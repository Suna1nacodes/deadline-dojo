SRC = src/pole.c
INC = -Iinclude

host:
	mkdir -p build
	gcc $(INC) $(SRC) src/main.c -o build/dojo_host -lm

qnx:
	mkdir -p build
	qcc -Vgcc_ntox86_64 $(INC) $(SRC) src/main.c -o build/dojo

clean:
	rm -rf build