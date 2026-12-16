.PHONY: all run run-file clean

all: main.c deque.c sort.c file.c timer.c tests.c deque.h sort.h file.h timer.h tests.h
	powershell -NoProfile -Command "Stop-Process -Name laba3 -Force -ErrorAction SilentlyContinue; exit 0"
	gcc -finput-charset=UTF-8 -fexec-charset=CP1251 main.c deque.c sort.c file.c timer.c tests.c -o laba3.exe

run: all
	./laba3.exe

run-file: all
	./laba3.exe --file result.txt

clean:
	rm -f laba3.exe