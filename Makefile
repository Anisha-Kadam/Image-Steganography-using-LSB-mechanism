OBJ := $(patsubst %.c, %.o, $(wildcard *.c))
Stego.exe :$(OBJ)
	gcc -o $@ $^
clean:
	rm Stego.exe *.o