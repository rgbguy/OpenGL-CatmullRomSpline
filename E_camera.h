#pragma once

#include "Global.hpp"
#include "vmath.h"

// camera
typedef struct EngineCamera
{
    vmath::vec3 pos;
    vmath::vec3 lookatPoint;
    vmath::mat4 viewMatrix;
    vmath::mat4 projectionMatrix;
    vmath::vec3 front = vmath::vec3(0.0f, 0.0f, -1.0f);
    vmath::vec3 up = vmath::vec3(0.0f, 1.0f, 0.0f);
    float speed = 0.1f;

    // moves pos based on keyW/A/S/D/Z/X (see E_inputs.h) and recomputes viewMatrix
    void update();
    // recomputes projectionMatrix for the given viewport size
    void resize(int width, int height);
} EngineCamera;

extern EngineCamera engineCamera;

//mouse
extern GLfloat xpos;
extern GLfloat ypos;
extern GLfloat yaw;
extern GLfloat pitch;
extern GLfloat lastX;
extern GLfloat lastY;

void mouse_callback(GLfloat xpos, GLfloat ypos);
