all: main_program test_program

main_program: main_program.o
	cc main_program.o -o main_program

test_program: test_program.o
	cc test_program.o -o test_program

main_program.o: main_program.c 421queue.h
	cc -c -g main_program.c -o main_program.o

test_program.o: test_program.c 421queue.h
	cc -c -g test_program.c -o test_program.o

421queue.h:
	# do nothing

