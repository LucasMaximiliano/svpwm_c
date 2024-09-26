CFLAGS  ?= -W -Wall -Wextra -Wundef -Wdouble-promotion -Wconversion
LDFLAGS ?= -lgsl -lgslcblas -lm

build: main.c minunit.c

main.exe:
	gcc main.c svpwm.c $(CFLAGS) $(LDFLAGS) -o ../bin/$@

minunit.exe:
	gcc minunit.c svpwm.c $(CFLAGS) $(LDFLAGS) -o ../bin/$@

test: minunit.exe
	../bin/minunit.exe

clean:
	rm ../bin/*.exe