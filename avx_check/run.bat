
@echo off

rem Call avx_check and print the value that it returns

.\dist\avx_check

@echo avx_check returned %ERRORLEVEL% 

rem Return value:
rem bit 1 - AVX
rem bit 2 - AVX2
rem bits 3,4,5,6 - AVX512F,...
rem so, for example, return value 3 would mean that both AVX and AVX2 are supported, but AVX512 instructions are not supported

pause

