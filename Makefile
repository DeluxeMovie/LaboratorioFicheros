GCC = gcc
BIBLIOTECAS = -lm

PROGRAMAS = laboratorio1

laboratorio1:
        $(GCC) lab.c $@.c -o $@
clear:
        $(RM) $(PROGRAMAS) *.o

