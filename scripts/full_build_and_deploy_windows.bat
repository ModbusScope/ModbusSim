echo on

REM Usage: scripts\full_build_and_deploy_windows.bat [qt-install-path]
REM Qt cache hit is communicated via QT_CACHE_HIT environment variable.

call scripts\setup_windows.bat %1
call scripts\build_windows.bat
call scripts\deploy_windows.bat
