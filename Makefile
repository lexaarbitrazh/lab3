.PHONY: all run clean

all: main.c deque.c sort.c file.c deque.h sort.h file.h
	powershell -NoProfile -Command "Stop-Process -Name laba3 -Force -ErrorAction SilentlyContinue; exit 0"
	gcc -finput-charset=UTF-8 -fexec-charset=CP1251 main.c deque.c sort.c file.c -o laba3.exe

run: all
	./laba3.exe

clean:
	rm -f laba3.exe