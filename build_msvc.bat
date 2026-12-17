@echo off
cl /nologo /O2 /std:c17 /W4 /WX br_mod97_nodiv.c /Fe:br_mod97_nodiv.exe
if errorlevel 1 exit /b 1
br_mod97_nodiv.exe
