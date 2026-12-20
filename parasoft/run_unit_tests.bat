@echo off
REM Build and run Parasoft unit tests (auto-generated + hand-authored)
REM with coverage on the host, using the local DTP license server.
REM Usage: run_unit_tests.bat [repo_root]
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
>> parasoft\local.settings.properties echo cpptest.license.network.edition=custom_edition
>> parasoft\local.settings.properties echo cpptest.license.custom_edition_features=C++test,Static Analysis,Flow Analysis,Unit Test,Coverage,Automation,DTP Publish,Desktop Command Line,AUTOSAR Rules,CWE Rules,DISA STIG Rules,HIC++ Rules,JSF Rules,MISRA Rules,MISRA C 2012 Rules,MISRA C++ 2023 Rules,OWASP Rules,Security Rules,SEI CERT C Rules,SEI CERT C++ Rules,Code Dependency Export,LLM Integration,Rust Extension
>> parasoft\local.settings.properties echo dtp.url=https://localhost:8443
>> parasoft\local.settings.properties echo dtp.user=skapion-demo
>> parasoft\local.settings.properties echo dtp.password=%DTP_PW%
>> parasoft\local.settings.properties echo dtp.project=SkapionDemo
>> parasoft\local.settings.properties echo report.associations=true
>> parasoft\local.settings.properties echo report.location.tags=true

%CPPTEST% ^
  -config "builtin://Run Unit Tests" ^
  -solution host_tests\SkapionDemo.sln ^
  -localsettings parasoft\local.settings.properties ^
  -report reports\unit_tests\report.html

if errorlevel 1 (
  echo ERROR: cpptestcli exited with a nonzero code; see the output above.
  exit /b 1
)

REM Publish the report to DTP through the Data Collector REST API.
curl -skf -u skapion-demo:%DTP_PW% -X POST -F "file=@reports/unit_tests/report.xml" "https://localhost:8082/api/v2/dataCollector"
if errorlevel 1 (
  echo ERROR: uploading the report to the DTP Data Collector failed.
  exit /b 1
)
echo Report published to DTP.

del parasoft\local.settings.properties
echo.
echo Report: %ROOT%\reports\unit_tests\report.html
endlocal
