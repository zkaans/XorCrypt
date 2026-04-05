@echo off
echo Derleniyor...
gcc main.c crypto.c -o encryptor.exe
if %errorlevel% neq 0 (
    echo Derleme hatasi! gcc kurulu oldugundan emin olun.
    exit /b %errorlevel%
)
echo Derleme basarili: encryptor.exe olusturuldu.
