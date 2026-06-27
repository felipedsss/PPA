@echo off
setlocal
REM del winmain.exe
set PATH=..\..\..\mingw\mingw64\bin
REM Definir variáveis
set CC=..\..\..\mingw\mingw64\bin\gcc.exe
set CFLAGS=-Wall --libs opencv2 -Wextra -pedantic -std=c11 -g -m64

REM Compilar o executável winmain
%CC% %CFLAGS% -o winmain.exe winmain.c -lopencv_core -lopencv_imgcodecs -lopencv_highgui

REM Echo a mensagem de compilação bem-sucedida
echo Compilation complete.

REM Executar o programa
.\winmain.exe

endlocal