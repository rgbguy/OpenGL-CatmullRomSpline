#ifndef _SHADER_H
#define _SHADER_H

#include "Global.hpp"

extern FILE* gpFile;

class Shader
{

private:
    GLuint shaderProgramObject;
    GLchar* shaderSourceCode;
    GLint status;
    GLint infoLogLength;
    GLchar* szInfoLog; 
public:
    Shader(const char* vertexShaderfilePath,const char* fragmentShaderfilePath);
    char* readShaderFromFile(const char* filePath); 
    void compileAndAttachShader(GLenum shaderType);
    void linkShader();
    GLuint getShaderProgramObject();
};



#endif