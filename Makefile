.PHONY: build run 

build:
	gcc -std=c99 -Wall parsing.c mpc.c -o minimalisp -ledit

run:
	./minimalisp
