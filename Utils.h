#include "vmath.h"

float lerp(float t1, float t2, float k)
{
    return k*t2 + (1-k)*t1;
}

float mapRange(float t1, float t2, float t)
{
    if(t1 == t2) return t1;
    return (t-t1)/(t2-t1);
}

vmath::vec3 lerpVec3(vmath::vec3 p1, vmath::vec3 p2, float t)
{
    vmath::vec3 ans;
    ans[0] = lerp(p1[0], p2[0], t);
    ans[1] = lerp(p1[1], p2[1], t);
    ans[2] = lerp(p1[2], p2[2], t);

    return ans;
}

vmath::vec3 catmullRom(vmath::vec3 P0, vmath::vec3 P1, vmath::vec3 P2, vmath::vec3 P3, float t)
{
    vmath::vec3 ans;
    ans[0] = 0.5 * ((2 * P1[0]) +	(-P0[0] + P2[0]) * t
    + (2*P0[0] - 5*P1[0] + 4*P2[0] - P3[0]) * t * t
    + (-P0[0] + 3*P1[0] - 3*P2[0] + P3[0]) * t * t * t);

    ans[1] = 0.5 * ((2 * P1[1]) +	(-P0[1] + P2[1]) * t
    + (2*P0[1] - 5*P1[1] + 4*P2[1] - P3[1]) * t * t
    + (-P0[1] + 3*P1[1] - 3*P2[1] + P3[1]) * t * t * t);

    ans[2] = 0.5 * ((2 * P1[2]) +	(-P0[2] + P2[2]) * t
    + (2*P0[2] - 5*P1[2] + 4*P2[2] - P3[2]) * t * t
    + (-P0[2] + 3*P1[2] - 3*P2[2] + P3[2]) * t * t * t);

    return ans;
}

vmath::vec3 bezier(vmath::vec3 A, vmath::vec3 B, vmath::vec3 C, float t)
{
    vmath::vec3 AB = lerpVec3(A, B, t);
    vmath::vec3 BC = lerpVec3(B, C, t);
    vmath::vec3 ABBC = lerpVec3(AB, BC, t);

    return ABBC;
}

