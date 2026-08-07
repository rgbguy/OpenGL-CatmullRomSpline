#include "E_camera.h"
#include "E_inputs.h"

#define DEBUG 0

using namespace vmath;

EngineCamera engineCamera;

//mouse
GLfloat xpos;
GLfloat ypos;
GLfloat yaw = -90.0f;
GLfloat pitch = 0.0f;
GLfloat lastX;
GLfloat lastY;

void mouse_callback(GLfloat xpos, GLfloat ypos)
{
	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;
	lastX = xpos;
	lastY = ypos;

	float sensitivity = 0.1f;
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;

	if (pitch > 89.0f)
		pitch = 89.0f;
	if (pitch < -89.0f)
		pitch = -89.0f;

	vec3 direction = vec3(cos(radians(yaw)) * cos(radians(pitch)), sin(radians(pitch)), sin(radians(yaw)) * cos(radians(pitch)));
	engineCamera.front = normalize(direction);
}

float time1 = 0.0f;

void EngineCamera::update()
{
	time1 += 0.01f;

#if DEBUG
    if (keyW) pos = pos + front * speed;
    if (keyS) pos = pos - front * speed;
    if (keyA) pos = pos - normalize(cross(front, up)) * speed;
    if (keyD) pos = pos + normalize(cross(front, up)) * speed;
    if (keyZ) pos = pos - cross(front, normalize(cross(front, up))) * speed;
    if (keyX) pos = pos + cross(front, normalize(cross(front, up))) * speed;
	lookatPoint = vec3(pos + front);
#else
	// pos = vmath::vec3(20.0f * sinf(time1/10.0f), 0.0, 0.0f);
	// lookatPoint = vmath::vec3(0.0f, 4.0f, -6.0f);
#endif

    viewMatrix = lookat(pos, lookatPoint, cross(normalize(cross(front, up)), front));
}

void EngineCamera::resize(int width, int height)
{
    projectionMatrix = perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}
