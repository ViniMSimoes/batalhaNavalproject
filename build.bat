@echo off
setlocal enabledelayedexpansion
chcp 65001 >nul
title Batalha Naval em C

echo =========================================================================
echo               COMPILANDO O JOGO BATALHA NAVAL EM C
echo =========================================================================
echo.

:: Verifica se o GCC esta no PATH
where gcc >nul 2>&1
if %ERRORLEVEL% equ 0 (
    set CC=gcc
    goto compile
)

:: Verifica no C:\MinGW\bin\gcc.exe
if exist "C:\MinGW\bin\gcc.exe" (
    set "CC=C:\MinGW\bin\gcc.exe"
    goto compile
)

echo [ERRO] O compilador GCC nao foi encontrado no sistema.
echo Por favor, certifique-se de que o MinGW ou GCC esteja instalado.
pause
exit /b 1

:compile
echo Compilando com %CC%...
"%CC%" -Wall -Wextra -O2 -std=c99 main.c ui.c board.c ai.c game.c -o batalha_naval.exe

if %ERRORLEVEL% equ 0 (
    echo.
    echo [SUCESSO] Compilacao concluida com exito! Executavel gerado: batalha_naval.exe
    echo.
    echo Pressione qualquer tecla para iniciar o jogo...
    pause >nul
    cls
    batalha_naval.exe
) else (
    echo.
    echo [ERRO] Falha durante a compilacao. Verifique os erros acima.
    pause
)
