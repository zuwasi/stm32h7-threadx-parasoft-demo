@echo off
REM Static analysis of the portable application modules with
REM Parasoft C/C++test Professional (license served by the local DTP).
REM Usage: run_static_analysis.bat [repo_root]
REM
REM The DTP password is read from the PARASOFT_DTP_PASSWORD environment
REM variable or from parasoft\dtp_password.txt (gitignored). It is passed to
REM cpptestcli through a temporary local settings file so it never appears on
REM the command line or in the generated reports.

setlocal
set ROOT=%~dp0..
if not "%~1"=="" set ROOT=%~1
set CPPTEST="C:\Program Files\Parasoft\C++test for Visual Studio (x86_64)\10.7\cpptestcli.exe"

if not exist %CPPTEST% (
  echo ERROR: Parasoft C++test not found at %CPPTEST%.
  echo Install C++test for Visual Studio 10.7 on this machine before running CI.
  exit /b 1
)

set DTP_PW=%PARASOFT_DTP_PASSWORD%
if "%DTP_PW%"=="" if exist "%ROOT%\parasoft\dtp_password.txt" set /p DTP_PW=<"%ROOT%\parasoft\dtp_password.txt"
if "%DTP_PW%"=="" (
  echo ERROR: set PARASOFT_DTP_PASSWORD or create parasoft\dtp_password.txt
  exit /b 1
)

cd /d "%ROOT%"

> parasoft\local.settings.properties echo parasoft.eula.accepted=true
>> parasoft\local.settings.properties echo license.network.url=https://localhost:8443
>> parasoft\local.settings.properties echo license.network.use.specified.server=true
>> parasoft\local.settings.properties echo license.network.auth.enabled=true
>> parasoft\local.settings.properties echo license.network.user=skapion-demo
>> parasoft\local.settings.properties echo license.network.password=%DTP_PW%
>> parasoft\local.settings.properties echo dtp.url=https://localhost:8443
>> parasoft\local.settings.properties echo dtp.user=skapion-demo
>> parasoft\local.settings.properties echo dtp.password=%DTP_PW%
>> parasoft\local.settings.properties echo dtp.project=SkapionDemo
>> parasoft\local.settings.properties echo report.dtp.publish=true

%CPPTEST% ^
  -config "builtin://MISRA C 2023 (MISRA C 2012)" ^
  -solution host_tests\SkapionDemo.sln ^
  -localsettings parasoft\local.settings.properties ^
  -report reports\static\report.html

if errorlevel 1 (
  echo ERROR: cpptestcli exited with a nonzero code; see the output above.
  exit /b 1
)

del parasoft\local.settings.properties
echo.
echo Report: %ROOT%\reports\static\report.html
endlocal
