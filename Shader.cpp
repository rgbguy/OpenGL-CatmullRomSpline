#include "Shader.hpp"

Shader::Shader(const char* vertexShaderfilePath,const char* fragmentShaderfilePath)
{
    shaderProgramObject = glCreateProgram();

    shaderSourceCode = readShaderFromFile(vertexShaderfilePath);

    compileAndAttachShader(GL_VERTEX_SHADER);

    shaderSourceCode = readShaderFromFile(fragmentShaderfilePath);

    compileAndAttachShader(GL_FRAGMENT_SHADER);

	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_COLOR, "aColor");
    glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

    linkShader();
}

GLuint Shader::getShaderProgramObject()
{
    return shaderProgramObject;
}

void Shader::compileAndAttachShader(GLenum shaderType)
{
    status=0;
	infoLogLength = 0;
	szInfoLog = NULL;

    GLuint shaderObject = glCreateShader(shaderType);

	glShaderSource(shaderObject, 1, (const GLchar**)&shaderSourceCode, NULL);

	glCompileShader(shaderObject);

    glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(shaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar*)malloc(infoLogLength);
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(shaderObject , infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "%d Shader Compilation Error Log : %s\n",shaderType, szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		//uninitialize();
	}

    glAttachShader(shaderProgramObject, shaderObject);
}

void Shader::linkShader()
{
    glLinkProgram(shaderProgramObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;

	glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == FALSE)
	{
		glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar*)malloc(infoLogLength);
			if (szInfoLog != NULL)
			{
				glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader Program Linking Error Log : %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
	}
}

char* Shader::readShaderFromFile(const char* filePath)
{
    // Local variables
	FILE* file = NULL;
	size_t fileLength; // because ftell return size_t
	char* shaderSourceCode = NULL;

	// code
	//fprintf(gpFile, "\n");

	// note
	// if we open in text mode then new line charcter is added and its not correctly read by fread but it is taken
	// account in ftell so we are using rb mode to open file in binary mode
	// open file in binary read mode
	if (fopen_s(&file, filePath, "rb") != 0)
	{
		fprintf(gpFile, "failed to opened the file :- %s\n", filePath);
	}

	// we have giving full path with name because we should knoe where is this filer located from log
	//fprintf(gpFile, "Successfully opened the file :- %s\n", filePath);
	fprintf(gpFile, "Successfully opened the file :- %s\n", filePath);

	// take a length of file
	fseek(file, 0, SEEK_END); // move file position indicator to end of file
	fileLength = ftell(file); // return current file position
	fseek(file, 0, SEEK_SET); // move file pointer back to start of file

	// if require SizeOfFile // write micro for this
	// fprintf(gpFile, "sizeof file :- %ld\n", fileLength);

	// dynamic memory allocation depending on file size
	shaderSourceCode = (char*)malloc(fileLength + 1); // +1 for null terminator

	if (shaderSourceCode == NULL)
	{
		fprintf(gpFile, "SHADER IO : Memory allocation failed for file size charcter array for file %s\n", filePath);
	}

	size_t readBytes = fread(shaderSourceCode, 1, fileLength, file);
	if (readBytes != fileLength)
	{
		fprintf(gpFile, "SHADER IO : fread() fails to read whole file,\n bytes Read By fread() = %zu \t fileLength = %zu\n", readBytes, fileLength);
	}
	//fprintf(gpFile, "\n");
	shaderSourceCode[readBytes] = '\0';

	fclose(file);

	return shaderSourceCode;
}