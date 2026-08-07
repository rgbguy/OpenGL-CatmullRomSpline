/*
 *   Copyright (c) 2025
 *   All rights reserved.
 */
#include "Global.hpp"
#include "ModelLoading.hpp"
#include "Shader.hpp"
#include "vmath.h"
using namespace vmath;

#define STB_IMAGE_IMPLEMENTATION
#include "common/stb_image/stb_image.h"

// OpenGl related libraries
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "common/assimp/lib/assimp-vc143-mt.lib")

// Custom headers
#include "Window.h"
#include "E_camera.h"
#include "E_inputs.h"
#include "Utils.h"

// Macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations

// Active window related variables
BOOL gbActiveWindow = FALSE;

// Exit key press related
BOOL gbEscapeKeyIsPressed = FALSE;

// Variables related to full screen
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

// Variables related to file I/O
char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;

// OpenGl related global variables
HDC ghdc = NULL;
HGLRC ghrc = NULL;

//================================IMGUI==============================================
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

void IMGUI_initialize();
void IMGUI_display();
void IMGUI_uninitialize();
static bool g_ImGuiInitialized = false; // GLOBAL

//===================================================================================

// Shader related global variables
GLuint shaderProgramObject = 0;
GLuint mvpMatrixUniform = 0;
GLuint textureSamplerUniform = 0;
GLuint textureID = 0;
//model Loading
MeshData gMesh;

#define DEBUG 1


void EnableConsole()
{
    AllocConsole(); // Create a console window

    FILE *fOut;
    freopen_s(&fOut, "CONOUT$", "w", stdout);

    FILE *fErr;
    freopen_s(&fErr, "CONOUT$", "w", stderr);

    FILE *fIn;
    freopen_s(&fIn, "CONIN$", "r", stdin);
}

// Entry-point function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    
    // Fucntion declaration
    int initialize(void);
    void display(void);
    void update(void);
    void uninitialize(void);

    EnableConsole();
    printf("Console logging now works!\n");

    // Variable declarations
    WNDCLASSEX wndclass;
    HWND hwnd;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR6");
    BOOL bDone = FALSE;

    // code

    // Create log file
    gpFile = fopen(gszLogFileName, "w");
    if (gpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log file creation failed!"), TEXT("Error!"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(gpFile, "Program started successfully \n");
    }

    // Window class initialization
    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // DC -> Device context. Keep in fixed memory.
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

    // Registration of Window class
    RegisterClassEx(&wndclass);

    // Find screen center coordinates
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    // Create Window
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,
                          szAppName,
                          TEXT("Sagar Kalbande"),
                          WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
                          screenWidth / 2 - WIN_WIDTH / 2,
                          screenHeight / 2 - WIN_HEIGHT / 2,
                          WIN_WIDTH,
                          WIN_HEIGHT,
                          NULL,
                          NULL,
                          hInstance,
                          NULL);

    ghwnd = hwnd;

    // Show window
    ShowWindow(hwnd, iCmdShow);

    // Paint background of window
    UpdateWindow(hwnd);

    // Initialize
    int result = initialize();

    if (result != 0)
    {
        fprintf(gpFile, "initiaize() failed \n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else
    {
        fprintf(gpFile, "initialize() completed successfully \n");
    }

    // Set this window as foreground and active window
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    // Game loop
    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) // GetMessage would only render when some message/input is called
        {
            if (msg.message == WM_QUIT)
            {
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            if (gbActiveWindow == TRUE)
            {
                if (gbEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }

                // Render
                display();

                // Update
                update();
            }
        }
    }

    // Uninitialize
    uninitialize();

    return ((int)msg.wParam);
}

// Callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam) // wPARAM 16 bit -> internally WORD - UINT - unsigned int (c) divided in HIBYTE/LOBYTE each 8 bit. Simlarly LPARAM (32 bit) -> LOWORD and HWORD
{
    // functin prototype
    void toggleFullscreen(void);
    void resize(int, int);
    void uninitialize(void);

    //================================IMGUI==============================================
    ImGui_ImplWin32_WndProcHandler(hwnd, iMsg, wParam, lParam);
    //===================================================================================
    // code
    switch (iMsg)
    {
    case WM_CREATE: // Essentially awake function
        ZeroMemory((void *)&wpPrev, sizeof(WINDOWPLACEMENT));
        wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;
    case WM_MOUSEMOVE:
    {
        xpos = GET_X_LPARAM(lParam);
        ypos = GET_Y_LPARAM(lParam);
        ImGuiIO& io = ImGui::GetIO();
        if (!io.WantCaptureMouse)
        {
            if (wParam & MK_LBUTTON)
            {
                mouse_callback(xpos, ypos);
            }
            else
            {
                lastX = xpos;
                lastY = ypos;
            }
        }
    }
	    break;
    case WM_SETFOCUS:
        gbActiveWindow = TRUE;
        break;
    case WM_KILLFOCUS:
        gbActiveWindow = FALSE;
        break;
    case WM_ERASEBKGND:
        return (0);
    case WM_SIZE: // lParam -> LOWORD contains width, HIWORD contains height
        resize(LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_ESCAPE: gbEscapeKeyIsPressed = TRUE; break;
        case 'W': keyW = true; break;
        case 'A': keyA = true; break;
        case 'S': keyS = true; break;
        case 'D': keyD = true; break;
        case 'Z': keyZ = true; break;
        case 'X': keyX = true; break;
        default: break;
        }
        break;
    case WM_KEYUP:
        switch (wParam)
        {
        case 'W': keyW = false; break;
        case 'A': keyA = false; break;
        case 'S': keyS = false; break;
        case 'D': keyD = false; break;
        case 'Z': keyZ = false; break;
        case 'X': keyX = false; break;
        default: break;
        }
        break;
    case WM_CHAR:
        switch (wParam)
        {
        case 'F':
        case 'f':
            if (gbFullScreen == FALSE)
            {
                toggleFullscreen();
                gbFullScreen = TRUE;
            }
            else
            {
                toggleFullscreen();
                gbFullScreen = FALSE;
            }
            break;
        default:
            break;
        }
        break;
    case WM_CLOSE:
        uninitialize();
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        break;
    }

    return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullscreen(void)
{
    // Variable decalrations // Stub function - function with no body
    MONITORINFO mi;

    // code
    if (gbFullScreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            ZeroMemory((void *)&mi, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }
        // ShowCursor(FALSE);
    }
    else
    {
        SetWindowPlacement(ghwnd, &wpPrev);
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // Function declaration
    void printGLInfo(void);
    void resize(int, int);
    void uninitialize(void);
    char* readShaderFromFile(const char* filePath);
    void loadTextureUsingSTBI(GLuint *texture, const char *filename);

    // Variable declaration
    PIXELFORMATDESCRIPTOR pfd; // How the info should be sent from GPU to monitor
    int iPixelFormatIndex = 0;
    GLenum glewResult;

    // code

    // PixelFormatDescriptor initialization // Can also use memset
    ZeroMemory((void *)&pfd, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cRedBits = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32;

    // Get dc
    ghdc = GetDC(ghwnd);

    if (ghdc == NULL)
    {
        fprintf(gpFile, "GetDC function failed! \n");
        return (-1);
    }

    // Get matching pixel format index using hdc and pfd
    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);

    if (iPixelFormatIndex == 0)
    {
        fprintf(gpFile, "ChoosePixelFormat function failed! \n");
        return (-2);
    }

    // Select the pixelformat of found index
    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        fprintf(gpFile, "SetPixelFormat function failed! \n");
        return (-3);
    }

    // Create rendering context using hdc, pfd and chosen pixel format
    ghrc = wglCreateContext(ghdc);

    if (ghrc == NULL)
    {
        fprintf(gpFile, "wglCreateContext function failed! \n");
        return (-4);
    }

    // Make this rendering context as current context
    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        fprintf(gpFile, "wglMakeCurrent function failed! \n");
        return (-5);
    }

    // initialize glew
    glewResult = glewInit();
    if (glewResult != GLEW_OK)
    {
        fprintf(gpFile, "glewInit() function failed! \n");
        return (-6);
    }
    //================================IMGUI==============================================
    IMGUI_initialize();
    g_ImGuiInitialized = true;
    //===================================================================================
    printGLInfo();

    Shader shader("./assets/shaders/shader.vert","./assets/shaders/shader.frag");
    shaderProgramObject = shader.getShaderProgramObject();

     // get the required uniform location from the shader
    mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
    textureSamplerUniform = glGetUniformLocation(shaderProgramObject, "uTexture");

    gMesh.LoadModel("assets/models/Monkey.obj");
    loadTextureUsingSTBI(&textureID, "assets/textures/templategrid_albedo.png");

    // From here onwards OpenGl code starts
    // depth related code
    glClearDepth(1.0f); // clear the depth value
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    // Tell Opengl to chose the color to clear the screen
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    // orthographic projection matrix
    engineCamera.projectionMatrix = vmath::mat4::identity(); // analogous to glLoadIdentity()

    // warmup resize
    // resize(WIN_WIDTH, WIN_HEIGHT);

    RECT rc;
    GetClientRect(ghwnd, &rc);

    fprintf(gpFile, "\nWIN_WIDTH %d, WIN_HEIGHT %d\n", WIN_WIDTH, WIN_HEIGHT);
    fprintf(gpFile, "Client Area Width %d, Client Area Height %d\n\n", rc.right - rc.left, rc.bottom - rc.top);

    resize(rc.right - rc.left, rc.bottom - rc.top);

    return (0);
}

void loadTextureUsingSTBI(GLuint* textureID,const char* fileName) {
	//variable declaration
	int width, height, nrComponents;

	//code
	glGenTextures(1, textureID);
	unsigned char* data = stbi_load(fileName, &width, &height, &nrComponents, 0);
	if (data)
	{
		GLenum format;
		if (nrComponents == 1)
			format = GL_RED;
		else if (nrComponents == 3)
			format = GL_RGB;
		else if (nrComponents == 4)
			format = GL_RGBA;
		glBindTexture(GL_TEXTURE_2D, *textureID);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		glGenerateTextureMipmap(*textureID);
		glBindTexture(GL_TEXTURE_2D, NULL);
	}
	else
	{
		//fprintf(gpFile, "Texture failed to load \n");
	}
}

vmath::vec3 posMonkey1 = vmath::vec3(0.0f, 0.0f, -6.0f);
vmath::vec3 posMonkey2 = vmath::vec3(3.0f, 0.0f, -6.0f);
vmath::vec3 posMonkey3 = vmath::vec3(0.0f, 4.0f, -6.0f);

void display(void)
{
    // code
    // Clear OpenGL buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgramObject);

    // ----------------------pyramid-------------------------
    // set CPU side transformations
    vmath::mat4 modelMatrix = vmath::mat4::identity();
    vmath::mat4 translationMatrix = vmath::mat4::identity();
    translationMatrix = vmath::translate(posMonkey1);
    modelMatrix = translationMatrix; // order is VIMP

    vmath::mat4 modelViewProjectionMatrix = vmath::mat4::identity();
    modelViewProjectionMatrix = engineCamera.projectionMatrix * engineCamera.viewMatrix * modelMatrix; // order is IMP
    glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    
    glBindTexture(GL_TEXTURE_2D, textureID);
    glActiveTexture(GL_TEXTURE0);
    glUniform1i(textureSamplerUniform, 0);
    glBindVertexArray(gMesh.vao);
    glDrawElements(GL_TRIANGLES, gMesh.indexCount, GL_UNSIGNED_INT, 0);


    modelMatrix = vmath::translate(posMonkey2); // order is VIMP
    modelViewProjectionMatrix = engineCamera.projectionMatrix * engineCamera.viewMatrix * modelMatrix; // order is IMP
    glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    glDrawElements(GL_TRIANGLES, gMesh.indexCount, GL_UNSIGNED_INT, 0);

    modelMatrix = vmath::translate(posMonkey3);// order is VIMP
    modelViewProjectionMatrix = engineCamera.projectionMatrix * engineCamera.viewMatrix * modelMatrix; // order is IMP
    glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    glDrawElements(GL_TRIANGLES, gMesh.indexCount, GL_UNSIGNED_INT, 0);


    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
    
    //================================IMGUI==============================================
    IMGUI_display();
    //================================IMGUI==============================================
    // Swap the buffers
    SwapBuffers(ghdc);
}

extern float time1;

void update(void)
{
    vmath::vec3 lerpedPos = lerpVec3(posMonkey3, posMonkey2, fabs(sinf(time1/10.0f)));

    vmath::vec3 CamPos_1 = vmath::vec3(5.0f, 5.0f, 0.0f);
    vmath::vec3 CamPos_2 = vmath::vec3(2.0f, 1.0f, 0.0f);
    vmath::vec3 CamPos_3 = vmath::vec3(-2.0f, 1.0f, 0.0f);
    vmath::vec3 CamPos_4 = vmath::vec3(-5.0f, 5.0f, 0.0f);

    if(time1 > 15.0 && time1 < 30.0f)
    {
        engineCamera.pos = catmullRom(CamPos_1, CamPos_2, CamPos_3, CamPos_4, mapRange(15, 30, time1));
    }
    else
    {
        engineCamera.pos = vmath::vec3(0.0f, 0.0f, 0.0f);
    }

    engineCamera.lookatPoint = posMonkey3;
    engineCamera.update();

    printf("%f\n", time1);
}

void printGLInfo(void)
{
    // variable declarations
    GLint numExtensions, i;

    // code
    // Print OpenGl information
    fprintf(gpFile, "OPENGL INFORMATION \n");
    fprintf(gpFile, "****************** \n");
    fprintf(gpFile, "OpenGL Vendor : %s \n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGL Renderer : %s \n", glGetString(GL_RENDERER));
    fprintf(gpFile, "OpenGL Version : %s \n", glGetString(GL_VERSION));
    fprintf(gpFile, "GLSL Version : %s \n", glGetString(GL_SHADING_LANGUAGE_VERSION));
    fprintf(gpFile, "****************** \n");

    // get number of extensions
    glGetIntegerv(GL_NUM_EXTENSIONS, &numExtensions);

    // print opengl extensions
    for (i = 0; i < numExtensions; i++)
    {
        fprintf(gpFile, "Extension %d: %s\n", i, glGetStringi(GL_EXTENSIONS, i));
    }
}

void resize(int width, int height)
{
    // code

    // If height becomes zero, then make height 1
    if (height <= 0)
    {
        height = 1;
    }

    // Set viewport
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    engineCamera.resize(width, height);
}

void uninitialize(void)
{
    // Fucntion declaration
    void toggleFullscreen(void);

    // If fullscreen restore to normal before exiting
    if (gbFullScreen == TRUE)
    {
        toggleFullscreen();
        gbFullScreen = FALSE;
    }

    //destroy gMesh
    gMesh.destroy();

    // check if shaderProgram exists -> get number of shaders -> create a buffer/array to hold shader objects of obtained size
    // -> get shaderobjects into this buffer, continue only if malloc succeeds -> start a loop for obtained number of shaders
    // -> inside this loop, detach and delete every shader from buffer/array -> free the buffer/array -> delete the shader program object
    if (shaderProgramObject)
    {
        glUseProgram(shaderProgramObject);
        GLint numShaders = 0;
        glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
        if (numShaders > 0)
        {
            GLuint *pShaders = (GLuint *)malloc(numShaders * sizeof(GLuint));
            if (pShaders != NULL)
            {
                glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);

                for (GLint i = 0; i < numShaders; i++)
                {
                    glDetachShader(shaderProgramObject, pShaders[i]);
                    glDeleteShader(pShaders[i]);
                    pShaders[i] = 0;
                }

                free(pShaders);
                pShaders = NULL;
            }
        }

        glUseProgram(0);
        glDeleteProgram(shaderProgramObject);
    }

    // Make hdc as current context by releasing renderic context as current context
    if (wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

    // Delete the rendering context
    if (ghrc)
    {
        wglDeleteContext(ghrc);
    }
    ghrc = NULL;

    // Release the dc
    if (ghdc)
    {
        ReleaseDC(ghwnd, ghdc);
    }
    ghrc = NULL;

    // Destroy window
    if (ghwnd)
    {
        DestroyWindow(ghwnd);
    }
    ghwnd = NULL;

    // Close the file
    if (gpFile)
    {
        fprintf(gpFile, "Program terminated successfully \n");
        fclose(gpFile);
        gpFile = NULL;
    }
    //================================IMGUI==============================================
    IMGUI_uninitialize();
    //===================================================================================
}

//================================IMGUI==============================================

void IMGUI_initialize()
{
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;  // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    // ImGui::StyleColorsClassic();

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_InitForOpenGL(ghwnd);
    ImGui_ImplOpenGL3_Init();
}

void IMGUI_display()
{
    ImGuiIO &io = ImGui::GetIO();
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Title");
    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
    ImGui::DragFloat("CameraSpeed", &engineCamera.speed, 0.05f, 0.0f, 2.0f);
    ImGui::End();

    // Rendering
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void IMGUI_uninitialize()
{
    if (g_ImGuiInitialized)
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        g_ImGuiInitialized = false;
    }
}

void draw_grid(float size, int divisions)
{
    glDisable(GL_LIGHTING);
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINES);
    for (int i = -divisions; i <= divisions; ++i)
    {
        float p = i * size / divisions;
        glVertex3f(p, 0.0f, -size);
        glVertex3f(p, 0.0f, size);

        glVertex3f(-size, 0.0f, p);
        glVertex3f(size, 0.0f, p);
    }
    glEnd();
    // glEnable(GL_LIGHTING);
}
