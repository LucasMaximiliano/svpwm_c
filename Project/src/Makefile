CFLAGS  ?= -W -Wall -Wextra -Wundef -Wdouble-promotion -Wconversion -g
LDFLAGS ?= -lgsl -lgslcblas -lm

build: main.exe minunit.exe

main.exe:
	gcc main.c svpwm.c $(CFLAGS) $(LDFLAGS) -o ../bin/$@

minunit.exe:
	gcc minunit.c svpwm.c testbench.c $(CFLAGS) $(LDFLAGS) -o ../bin/$@

test: minunit.exe
	../bin/minunit.exe

run: main.exe
	../bin/main.exe

clean:
	rm ../bin/*.exe