#pragma once

#include<windows.h>
#include <windowsx.h>
#include<stdlib.h>
#include <iostream>
#include <string>

#include<GL/glew.h>
#include<GL/gl.h>


enum
{
	AMC_ATTRIBUTE_POSITION = 0,
	AMC_ATTRIBUTE_COLOR,
	AMC_ATTRIBUTE_NORMAL,
	AMC_ATTRIBUTE_TEXCOORD
};

//File IO
extern FILE* gpFile;