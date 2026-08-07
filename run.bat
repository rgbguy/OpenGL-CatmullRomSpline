@echo off

if exist bin\Window.exe del bin\Window.exe
if exist intermediate\*.obj del intermediate\*.obj
if exist intermediate\*.res del intermediate\*.res
if exist Log.txt del Log.txt

if not exist intermediate mkdir intermediate
if not exist bin mkdir bin

cl.exe /c /EHsc /std:c++17 /I C:\glew-2.1.0\include /I common/assimp/include /I common/imgui/headers ^
    OGL.cpp ^
    ModelLoading.cpp ^
    Shader.cpp ^
    E_camera.cpp ^
    E_inputs.cpp ^
    common/imgui/source/imgui.cpp ^
    common/imgui/source/imgui_draw.cpp ^
    common/imgui/source/imgui_tables.cpp ^
    common/imgui/source/imgui_widgets.cpp ^
    common/imgui/source/imgui_demo.cpp ^
    common/imgui/source/imgui_impl_win32.cpp ^
    common/imgui/source/imgui_impl_opengl3.cpp ^
    common/imgui/source/ImGuiFileDialog.cpp ^
    /Fo"intermediate\\"

rc.exe /fo intermediate\Window.res Window.rc

Link.exe intermediate\OGL.obj intermediate\ModelLoading.obj intermediate/Shader.obj intermediate\E_camera.obj intermediate\E_inputs.obj intermediate\Window.res ^
    intermediate\imgui.obj intermediate\imgui_demo.obj ^
    intermediate\imgui_draw.obj intermediate\imgui_widgets.obj intermediate\imgui_tables.obj ^
    intermediate\imgui_impl_opengl3.obj intermediate\imgui_impl_win32.obj intermediate\ImGuiFileDialog.obj ^
    /LIBPATH:C:\glew-2.1.0\lib\Release\x64 User32.lib Gdi32.lib OpenGL32.lib ^
    /SUBSYSTEM:WINDOWS /OUT:bin\Window.exe


bin\Window.exe

