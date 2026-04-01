@echo off
echo Compiling the C++ files...
g++ main.cpp 1_lexical.cpp 2_syntax.cpp 3_semantic.cpp 4_icg.cpp 5_opt.cpp 6_codegen.cpp -o compiler_demo.exe
if %ERRORLEVEL% NEQ 0 (
    echo Compilation failed!
    exit /b %ERRORLEVEL%
)
echo Compilation successful. Running the program...
echo.
compiler_demo.exe
