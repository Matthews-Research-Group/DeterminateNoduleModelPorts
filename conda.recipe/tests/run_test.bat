setlocal EnableDelayedExpansion

set "builddir=build_test"
if not exist "!builddir!" mkdir "!builddir!"
if !errorlevel! neq 0 exit /b !errorlevel!
cd "!builddir!"
cmake -S ..\\cpp\\tests\\consumer -B . -G Ninja ^
      -D CMAKE_BUILD_TYPE=Release ^
      -D CMAKE_VERBOSE_MAKEFILE:BOOL=ON ^
      -D CMAKE_MESSAGE_LOG_LEVEL:STRING=DEBUG
if !errorlevel! neq 0 exit /b !errorlevel!
cmake --build . --config Release
if !errorlevel! neq 0 exit /b !errorlevel!

consumer.exe
if !errorlevel! neq 0 exit /b !errorlevel!

cd ..

@endlocal
