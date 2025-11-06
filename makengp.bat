@echo off

for /f %%p in ('cd') do set _currentpath=%%p

echo %_currentpath%
cd ..\..
for /f %%p in ('cd') do set _ngpcpath=%%p
cd %_currentpath%

echo %_ngpcpath%

path=%PATH%;%_ngpcpath%\t900\bin
SET THOME=%_ngpcpath%\t900\
PROMPT $P$_NGPC$G
DEL *.rel
echo #define NOSAVE>nosave.h
make
DEL VGMTEST_NOSAVE.ngp
REN VGMTEST.ngp VGMTEST_NOSAVE.ngp
echo #define _NOSAVE>nosave.h
make
if ERRORLEVEL 1 GOTO debug

ECHO Padding:
echo ff ff ff ff ff ff ff ff>ff.txt
certutil -decodehex ff.txt ff.pad
FOR /L %%f IN (1,1,18) DO (
    ECHO PASS %%f
    COPY /b ff.pad+ff.pad ff.pad2 >NUL
    DEL ff.pad
    REN ff.pad2 ff.pad
)
copy /b VGMTEST.ngp+ff.pad TEMP.ngp
del VGMTEST.ngp
del ff.txt
del ff.pad
ren TEMP.ngp VGMTEST.ngp
fsutil file setEOF MRROBOT.ngp 2097152

for %%g in (VGMTEST.ngp) do %%g

goto end
:debug
:end