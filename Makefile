CC=gcc
CFLAGS=-Wall -Wextra -std=c99 -g
SRC=$(wildcard src/*.c)

sirius.exe: $(SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o $@ $(SRC)

teste: sirius.exe
	powershell -ExecutionPolicy Bypass -File scripts/testar.ps1

teste-pre: sirius.exe
	powershell -ExecutionPolicy Bypass -File scripts/testar.ps1 -Suite preprocessador

teste-lexico: sirius.exe
	powershell -ExecutionPolicy Bypass -File scripts/testar.ps1 -Suite lexico

teste-sintatico: sirius.exe
	powershell -ExecutionPolicy Bypass -File scripts/testar.ps1 -Suite sintatico

teste-semantico: sirius.exe
	powershell -ExecutionPolicy Bypass -File scripts/testar.ps1 -Suite semantico

# Linux/macOS (sem PowerShell)
teste-linux: sirius.exe
	sh scripts/testar.sh

clean:
	-cmd /c "del /Q sirius.exe *.o 2>nul"
#	se tiver o sh do MSYS2 no PATH, tambem funciona: rm -f sirius.exe *.o
