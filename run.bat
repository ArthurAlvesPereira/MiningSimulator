@echo off
echo Compilando...
make
if %errorlevel% neq 0 (
    echo.
    echo [ERRO] Falha na compilacao!
    pause
    exit /b %errorlevel%
)

echo.
echo Compilacao OK! Iniciando o jogo...
bin\jogo.exe
