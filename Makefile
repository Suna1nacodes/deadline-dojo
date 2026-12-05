SRC = src/pole.c src/pid.c
INC = -Iinclude

host:
	mkdir -p build
	gcc $(INC) $(SRC) src/main.c -o build/dojo_host -lm

qnx:
	mkdir -p build
	qcc -Vgcc_ntox86_64 $(INC) $(SRC) src/main.c -o build/dojo

test:
	mkdir -p build
	gcc $(INC) src/pole.c tests/test_pole.c -o build/test_pole -lm
	./build/test_pole
	gcc $(INC) src/pole.c src/pid.c tests/test_pid.c -o build/test_pid -lm
	./build/test_pid

clean:
	rm -rf build