CC ?= cc
CFLAGS ?= -O2 -std=c17 -Wall -Wextra -Werror -pthread
LDFLAGS ?= -lm -pthread

all: br_mod97_nodiv

br_mod97_nodiv: br_mod97_nodiv.c
	$(CC) $(CFLAGS) br_mod97_nodiv.c -o br_mod97_nodiv $(LDFLAGS)

test: br_mod97_nodiv
	./br_mod97_nodiv

prove:
	python3 verify_z3.py

clean:
	rm -f br_mod97_nodiv br_mod97_nodiv.exe br_mod97_nodiv.obj

.PHONY: all test prove clean
