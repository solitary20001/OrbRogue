@echo off
setlocal
set "ORB_VS_ROOT="
set "ORB_VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%ORB_VSWHERE%" goto no_visual_studio
for /f "usebackq tokens=*" %%i in (`"%ORB_VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "ORB_VS_ROOT=%%i"
if not defined ORB_VS_ROOT goto no_visual_studio
call "%ORB_VS_ROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64
if errorlevel 1 goto failed
"%ORB_VS_ROOT%\MSBuild\Current\Bin\amd64\MSBuild.exe" "%~dp0CppCLR_WinFormsProject1\CppCLR_WinFormsProject1.vcxproj" /m /p:Configuration=Release /p:Platform=x64
if errorlevel 1 goto failed
start "Orb Course Demo" "%~dp0bin\x64\Release\OrbCourseDemo.exe"
exit /b 0
:no_visual_studio
echo Visual Studio C++ tools were not found. Open OrbCourseDemo.sln in Visual Studio.
echo Install the C++ desktop workload, C++/CLI support, and .NET Framework 4.7.2 targeting pack.
pause
exit /b 1
:failed
echo Build failed. Read the first compiler error above or build OrbCourseDemo.sln in Visual Studio.
pause
exit /b 1
