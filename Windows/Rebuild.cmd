@echo off
setlocal
cd /d "%~dp0"
set "CSC=%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
if not exist "%CSC%" set "CSC=%WINDIR%\Microsoft.NET\Framework\v4.0.30319\csc.exe"
if not exist "%CSC%" (
 echo Install the .NET Framework 4.x developer tools to rebuild.
 pause
 exit /b 1
)
"%CSC%" /nologo /target:winexe /optimize+ /out:LumiVU.exe /reference:System.dll,System.Core.dll,System.Drawing.dll,System.Windows.Forms.dll LumiVU.cs
if errorlevel 1 pause
