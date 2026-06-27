@echo off
setlocal
del winmain.exe
set PATH=..\..\..\mingw\mingw64\bin
REM Definir variáveis
set CC=..\..\..\mingw\mingw64\bin\gcc.exe
set CFLAGS=-Wall -fopenmp -Wextra -pedantic -std=c11 -g -m64

REM Compilar o executável winmain
%CC% %CFLAGS% -o winmain.exe winmain.c -lgomp

REM Echo a mensagem de compilação bem-sucedida
echo Compilation complete.

REM Definir o número de threads para OpenMP
set OMP_NUM_THREADS=5

REM Executar o programa
.\winmain.exe

endlocal