all: main.c deque.c sort.c deque.h sort.h
	gcc -finput-charset=UTF-8 -fexec-charset=CP1251 main.c deque.c sort.c -o laba3.exe

run: all
	./laba3.exe

clean:
	rm -f laba3.exe