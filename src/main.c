#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#if defined(_WIN32)
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#else
#include <lua5.4/lua.h>
#include <lua5.4/lauxlib.h>
#include <lua5.4/lualib.h>
#endif
#include <cglm/cglm.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <dirent.h>
#include <dirent.h>


#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_IMPLEMENTATION
#define NK_GLFW_GL3_IMPLEMENTATION
#include "nuklear.h"
#include "nuklear_glfw_gl3.h"

float vertices[] = {

    -0.5f, -0.5f, -0.5f,  0.09375f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.12500f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.12500f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.12500f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.09375f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.09375f, 0.03125f,

    -0.5f, -0.5f,  0.5f,  0.09375f, 0.03125f,
     0.5f, -0.5f,  0.5f,  0.12500f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.12500f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.12500f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.09375f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.09375f, 0.03125f,

    -0.5f,  0.5f,  0.5f,  0.12500f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.09375f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.09375f, 0.03125f,
    -0.5f, -0.5f, -0.5f,  0.09375f, 0.03125f,
    -0.5f, -0.5f,  0.5f,  0.12500f, 0.03125f,
    -0.5f,  0.5f,  0.5f,  0.12500f, 0.0f,

     0.5f,  0.5f,  0.5f,  0.09375f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.12500f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.12500f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.12500f, 0.03125f,
     0.5f, -0.5f,  0.5f,  0.09375f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.09375f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.03125f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.03125f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.03125f, 0.03125f,

    -0.5f,  0.5f, -0.5f,  0.0f,     0.03125f,
     0.5f,  0.5f, -0.5f,  0.03125f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.03125f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.03125f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,     0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,     0.03125f,

    -0.5f, -0.5f, -0.5f,  0.03125f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
    -0.5f,  0.5f, -0.5f,  0.03125f, 0.03125f,
    -0.5f, -0.5f, -0.5f,  0.03125f, 0.0f,

    -0.5f, -0.5f,  0.5f,  0.03125f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,
    -0.5f,  0.5f,  0.5f,  0.03125f, 0.03125f,
    -0.5f, -0.5f,  0.5f,  0.03125f, 0.0f,

    -0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,
    -0.5f,  0.5f, -0.5f,  0.03125f, 0.03125f,
    -0.5f, -0.5f, -0.5f,  0.03125f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.03125f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,

     0.5f,  0.5f,  0.5f,  0.03125f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.03125f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.03125f, 0.03125f,

    -0.5f, -0.5f, -0.5f,  0.03125f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.03125f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.03125f, 0.03125f,

    -0.5f,  0.5f, -0.5f,  0.03125f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.06250f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.06250f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.03125f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.03125f, 0.03125f,

    -0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.09375f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.09375f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.09375f, 0.03125f,
    -0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
    -0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,

    -0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.09375f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.09375f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.09375f, 0.03125f,
    -0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,
    -0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,

    -0.5f,  0.5f,  0.5f,  0.09375f, 0.03125f,
    -0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
    -0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.06250f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.09375f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.09375f, 0.03125f,

     0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.09375f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.09375f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.09375f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.06250f, 0.03125f,

    -0.5f, -0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f, -0.5f, -0.5f,  0.09375f, 0.03125f,
     0.5f, -0.5f,  0.5f,  0.09375f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.09375f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.06250f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.06250f, 0.03125f,

    -0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f,
     0.5f,  0.5f, -0.5f,  0.09375f, 0.03125f,
     0.5f,  0.5f,  0.5f,  0.09375f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.09375f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.06250f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.06250f, 0.03125f
};

const char* realRTFragSrc =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec2 TexCoord;\n"
    "uniform vec3 camPos;\n"
    "uniform mat4 invPV;\n"
    "uniform vec4 edBoxPos[32];\n"
    "uniform vec4 edBoxHalf[32];\n"
    "uniform vec4 edBoxCol[32];\n"
    "uniform int edBoxCount;\n"
    "vec3 hitN;\n"
    "float hitBox(vec3 ro, vec3 rd, vec3 bmin, vec3 bmax) {\n"
    "   vec3 invD = 1.0 / rd;\n"
    "   vec3 t0 = (bmin - ro) * invD;\n"
    "   vec3 t1 = (bmax - ro) * invD;\n"
    "   vec3 tmin = min(t0, t1);\n"
    "   vec3 tmax = max(t0, t1);\n"
    "   float tn = max(max(tmin.x, tmin.y), tmin.z);\n"
    "   float tf = min(min(tmax.x, tmax.y), tmax.z);\n"
    "   if (tf < max(tn, 0.0)) return -1.0;\n"
    "   hitN = -sign(rd) * step(tmin.yzx, tmin.xyz) * step(tmin.zxy, tmin.xyz);\n"
    "   return tn;\n"
    "}\n"
    "float hitSphere(vec3 ro, vec3 rd, vec3 ce, float ra) {\n"
    "   vec3 oc = ro - ce;\n"
    "   float b = dot(oc, rd);\n"
    "   float c = dot(oc, oc) - ra * ra;\n"
    "   float h = b * b - c;\n"
    "   if (h < 0.0) return -1.0;\n"
    "   float t = -b - sqrt(h);\n"
    "   if (t < 0.0) return -1.0;\n"
    "   hitN = normalize((ro + rd * t) - ce);\n"
    "   return t;\n"
    "}\n"
    "void main() {\n"
    "   vec2 ndc = TexCoord * 2.0 - 1.0;\n"
    "   vec4 nearP = invPV * vec4(ndc, -1.0, 1.0); nearP /= nearP.w;\n"
    "   vec4 farP  = invPV * vec4(ndc,  1.0, 1.0); farP  /= farP.w;\n"
    "   vec3 ro = camPos;\n"
    "   vec3 rd = normalize(farP.xyz - nearP.xyz);\n"
    "   vec3 sunDir = normalize(vec3(0.65, 0.72, 0.35));\n"
    "   vec3 sky = mix(vec3(0.78, 0.54, 0.44), vec3(0.28, 0.48, 0.78), clamp(rd.y * 1.5 + 0.2, 0.0, 1.0));\n"
    "   float bestT = 1e9; int hitIdx = -1; vec3 bestN = vec3(0.0, 1.0, 0.0);\n"
    "   for (int i = 0; i < edBoxCount; i++) {\n"
    "       float t = (edBoxPos[i].w > 0.5) ? hitSphere(ro, rd, edBoxPos[i].xyz, edBoxHalf[i].x) : hitBox(ro, rd, edBoxPos[i].xyz - edBoxHalf[i].xyz, edBoxPos[i].xyz + edBoxHalf[i].xyz);\n"
    "       if (t > 0.001 && t < bestT) { bestT = t; hitIdx = i; bestN = hitN; }\n"
    "   }\n"
    "   if (hitIdx < 0) {\n"
    "       FragColor = vec4(sky + pow(max(dot(rd, sunDir), 0.0), 64.0) * vec3(1.4, 1.1, 0.7), 1.0);\n"
    "       return;\n"
    "   }\n"
    "   vec3 p = ro + rd * bestT + bestN * 0.005;\n"
    "   float shadow = 1.0;\n"
    "   for (int i = 0; i < edBoxCount; i++) {\n"
    "       float st = (edBoxPos[i].w > 0.5) ? hitSphere(p, sunDir, edBoxPos[i].xyz, edBoxHalf[i].x) : hitBox(p, sunDir, edBoxPos[i].xyz - edBoxHalf[i].xyz, edBoxPos[i].xyz + edBoxHalf[i].xyz);\n"
    "       if (st > 0.001) { shadow = 0.22; break; }\n"
    "   }\n"
    "   vec3 direct = edBoxCol[hitIdx].rgb * (max(dot(bestN, sunDir), 0.0) * shadow + 0.24);\n"
    "   vec3 rrd = reflect(rd, bestN);\n"
    "   float rBestT = 1e9; int rHit = -1; vec3 rBestN = vec3(0.0, 1.0, 0.0);\n"
    "   for (int i = 0; i < edBoxCount; i++) {\n"
    "       float rt = (edBoxPos[i].w > 0.5) ? hitSphere(p, rrd, edBoxPos[i].xyz, edBoxHalf[i].x) : hitBox(p, rrd, edBoxPos[i].xyz - edBoxHalf[i].xyz, edBoxPos[i].xyz + edBoxHalf[i].xyz);\n"
    "       if (rt > 0.001 && rt < rBestT) { rBestT = rt; rHit = i; rBestN = hitN; }\n"
    "   }\n"
    "   vec3 bounce = mix(vec3(0.78, 0.54, 0.44), vec3(0.28, 0.48, 0.78), clamp(rrd.y * 1.5 + 0.2, 0.0, 1.0));\n"
    "   if (rHit >= 0) bounce = edBoxCol[rHit].rgb * (max(dot(rBestN, sunDir), 0.0) + 0.25);\n"
    "   FragColor = vec4(mix(direct, bounce, edBoxCol[hitIdx].a), 1.0);\n"
    "}\n";

const char* vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 apos;\n"
    "layout (location = 1) in vec2 aTex;\n"
    "layout (location = 2) in vec3 aColor;\n"
    "out vec2 TexCoord;\n"
    "out vec3 VertColor;\n"
    "out vec3 FragPos;\n"
    "uniform mat4 mvp;\n"
    "void main() {\n"
    "   gl_Position = mvp * vec4(apos, 1.0);\n"
    "   TexCoord = aTex;\n"
    "   FragPos = apos;\n"
    "   VertColor = aColor;\n"
    "}\0";

const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec2 TexCoord;\n"
    "in vec3 FragPos;\n"
    "in vec3 VertColor;\n"
    "uniform sampler2D ourTexture;\n"
    "uniform int inShadow;\n"
    "uniform vec3 tintColor;\n"
    "uniform int rtLevel;\n"
    "void main() {\n"
    "   vec2 pixelCoord = clamp(TexCoord * 512.0, floor(TexCoord * 32.0 - 0.001) * 16.0 + 0.1, (floor(TexCoord * 32.0 - 0.001) + 1.0) * 16.0 - 0.1);\n"
    "   vec4 texColor = texture(ourTexture, pixelCoord / 512.0);\n   if (texColor.a < 0.1) discard;\n   if (texColor.a < 0.1) discard;\n"
    "\n"
    "   vec3 normal = normalize(cross(dFdx(FragPos), dFdy(FragPos)));\n"
    "   vec3 sunDir = normalize(vec3(0.65, 0.65, 0.35));\n"
    "   float sunLight = max(dot(normal, sunDir), 0.0);\n"
    "\n"
    "   if (inShadow == 1) {\n"
    "       sunLight = 0.0;\n"
    "   }\n"
    "\n"
    "   float brightness = 0.45 + 0.55 * sunLight;\n"
    "   vec3 aoTerm = (rtLevel == 0) ? vec3(1.0) : ((rtLevel == 1) ? mix(vec3(1.0), VertColor, 0.65) : pow(VertColor, vec3(1.25)));\n"
    "   vec3 sunBounce = (rtLevel == 2) ? texColor.rgb * vec3(0.14, 0.10, 0.05) * sunLight : vec3(0.0);\n"
    "   vec3 lit = (texColor.rgb * brightness * tintColor * aoTerm + sunBounce) * vec3(1.06, 0.98, 0.90);\n"
    "   float fogFactor = clamp((gl_FragCoord.z / gl_FragCoord.w - 75.0) / 240.0, 0.0, 0.78);\n"
    "   vec3 fogColor = vec3(0.78, 0.54, 0.44);\n"
    "   float alpha = (VertColor.b > 1.45 && VertColor.r < 0.7) ? 0.36 : texColor.a;\n"
    "   if (alpha < 0.9 && alpha > 0.1) lit = mix(lit, vec3(0.65, 0.92, 1.0), 0.45);\n"
    "   FragColor = vec4(mix(lit, fogColor, fogFactor), alpha);\n"
    "}\0";

void setTileColor(unsigned char* atlas, int tileX, int tileY, unsigned char r, unsigned char g, unsigned char b) {
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int px = tileX * 16 + x;
            int py = tileY * 16 + y;
            int index = (py * 512 + px) * 4;

            int shade = ((x + y) % 2 == 0) ? 0 : -15;

            atlas[index + 0] = (r + shade < 0) ? 0 : r + shade;
            atlas[index + 1] = (g + shade < 0) ? 0 : g + shade;
            atlas[index + 2] = (b + shade < 0) ? 0 : b + shade;
            atlas[index + 3] = 255;
        }
     }
}

vec3 camPos   = {8.0f, 2.0f, 14.0f};
vec3 camFront = {0.0f, 0.0f, -1.0f};
vec3 camUp    = {0.0f, 1.0f, 0.0f};

float yaw   = -90.0f;
float pitch = 0.0f;
float lastX = 1920.0f / 2.0f;
float lastY = 1080.0f / 2.0f;
int firstMouse = 1;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = (float)xposIn;
    float ypos = (float)yposIn;

      if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) != GLFW_PRESS) {
        firstMouse = 1;
        return;
    }

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = 0;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    vec3 front;
    front[0] = cosf(glm_rad(yaw)) * cosf(glm_rad(pitch));
    front[1] = sinf(glm_rad(pitch));
    front[2] = sinf(glm_rad(yaw)) * cosf(glm_rad(pitch));
    glm_vec3_normalize_to(front, camFront);
}

#define WORLD_X 256
#define WORLD_Y 96
#define WORLD_Z 256
unsigned char world[WORLD_X][WORLD_Y][WORLD_Z] = {0};
int worldMeshDirty = 1;
int maxWorldY = 36;
int gameState = 0;
char newWorldName[64] = "MyNewWorld";
int newWorldNameLen = 10;
int newWorldType = 1;
char newWorldSeedStr[32] = "1337";
int newWorldSeedLen = 4;
unsigned int worldVAO = 0, worldVBO = 0;
int worldVertexCount = 0;
#define MAX_BATCH_VERTS 262144
float* batchVerts = NULL;

int inBounds(int x, int y, int z) {
    return x >= 0 && x < WORLD_X &&
           y >= 0 && y < WORLD_Y &&
           z >= 0 && z < WORLD_Z;
}

int isBlockHidden(int x, int y, int z) {
    if (x <= 0 || x >= WORLD_X - 1 ||
        y <= 0 || y >= WORLD_Y - 1 ||
        z <= 0 || z >= WORLD_Z - 1) return 0;
    return world[x+1][y][z] != 0 && world[x-1][y][z] != 0 &&
           world[x][y+1][z] != 0 && world[x][y-1][z] != 0 &&
           world[x][y][z+1] != 0 && world[x][y][z-1] != 0;
}

int softwareRT = 1; // 0 = OFF, 1 = LOW, 2 = HIGH
int soundEnabled = 1;
void playRetroSound(int type);
int walkMode = 0;
float playerVelY = 0.0f;
int playerGrounded = 0;

int isInShadow(int x, int y, int z) {
    if (softwareRT == 0) return 0;
    int maxStep = (softwareRT == 2) ? 24 : 8;
    for (int step = 1; step < maxStep; step++) {
        int checkX = x + (step / 2);
        int checkY = y + step;
        int checkZ = z;

        if (!inBounds(checkX, checkY, checkZ)) break;
        if (world[checkX][checkY][checkZ] != 0) return 1;
    }
    return 0;
}

unsigned char switchOn[WORLD_X][WORLD_Y][WORLD_Z] = {0};
unsigned char powered[WORLD_X][WORLD_Y][WORLD_Z] = {0};

#define CHUNK_SIZE 16
#define CHUNKS_X (WORLD_X / CHUNK_SIZE)
#define CHUNKS_Z (WORLD_Z / CHUNK_SIZE)
unsigned int chunkVAO[CHUNKS_X][CHUNKS_Z] = {0};
unsigned int chunkVBO[CHUNKS_X][CHUNKS_Z] = {0};
int chunkVertCount[CHUNKS_X][CHUNKS_Z] = {0};
int chunkDirty[CHUNKS_X][CHUNKS_Z] = {0};
int chunksInitialized = 0;
static float chunkScratch[262144 * 8];

void spawnPhysicsBox(int type, float throwSpeed);
void spawnPhysicsToy(int blockType, int toyType, float throwSpeed);
int selectedBlock = 1;

void modifyBlock(int action) {
    playRetroSound(4);
    vec3 rayPos;
    glm_vec3_copy(camPos, rayPos);

    int prevX = (int)roundf(rayPos[0]);
    int prevY = (int)roundf(rayPos[1]);
    int prevZ = (int)roundf(rayPos[2]);

    for (float dist = 0.0f; dist < 8.0f; dist += 0.05f) {
        vec3 step;
        glm_vec3_scale(camFront, dist, step);
        glm_vec3_add(camPos, step, rayPos);

        int bx = (int)roundf(rayPos[0]);
        int by = (int)roundf(rayPos[1]);
        int bz = (int)roundf(rayPos[2]);

        if (inBounds(bx, by, bz) && world[bx][by][bz] != 0) {
            if (action == 0) {
                world[bx][by][bz] = 0; int cx = bx/16, cz = bz/16; chunkDirty[cx][cz] = 1; if (cx>0 && bx%16==0) chunkDirty[cx-1][cz]=1; if (cx<15 && bx%16==15) chunkDirty[cx+1][cz]=1; if (cz>0 && bz%16==0) chunkDirty[cx][cz-1]=1; if (cz<15 && bz%16==15) chunkDirty[cx][cz+1]=1;
            } else if (action == 1 && inBounds(prevX, prevY, prevZ)) {
                if (world[prevX][prevY][prevZ] == 0 || world[prevX][prevY][prevZ] == 10) { if (prevY + 2 > maxWorldY) maxWorldY = prevY + 2;
                    world[prevX][prevY][prevZ] = selectedBlock; int cx = prevX/16, cz = prevZ/16; chunkDirty[cx][cz] = 1; if (cx>0 && prevX%16==0) chunkDirty[cx-1][cz]=1; if (cx<15 && prevX%16==15) chunkDirty[cx+1][cz]=1; if (cz>0 && prevZ%16==0) chunkDirty[cx][cz-1]=1; if (cz<15 && prevZ%16==15) chunkDirty[cx][cz+1]=1; }
            }
            return;
        }

        prevX = bx;
        prevY = by;
        prevZ = bz;
    }
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    if (yoffset > 0) {
        selectedBlock--;
        if (selectedBlock < 1) selectedBlock = 13;
    } else if (yoffset < 0) {
        selectedBlock++;
        if (selectedBlock > 13) selectedBlock = 1;
    }

    if (selectedBlock == 1) printf("Selected: [1] Grass Block\n");
    if (selectedBlock == 2) printf("Selected: [2] Dirt Block\n");
    if (selectedBlock == 3) printf("Selected: [3] Stone Block\n");
    if (selectedBlock == 4) printf("Selected: [4] Power Switch (Press F to flip!)\n");
    if (selectedBlock == 5) printf("Selected: [5] Circuit Wire\n");
    if (selectedBlock == 6) printf("Selected: [6] Circuit Lamp\n");
}

float crosshairVertices[] = {

    -0.012f, -0.002f,   0.012f, -0.002f,   0.012f,  0.002f,
     0.012f,  0.002f,  -0.012f,  0.002f,  -0.012f, -0.002f,

    -0.0012f, -0.021f,  0.0012f, -0.021f,  0.0012f,  0.021f,
     0.0012f,  0.021f, -0.0012f,  0.021f, -0.0012f, -0.021f
};

const char* uiVertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec2 aPos;\n"
    "void main() {\n"
    "   gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "}\0";

const char* uiFragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main() {\n"
    "   FragColor = vec4(1.0, 1.0, 1.0, 1.0);\n"
    "}\0";

void saveWorld(const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (f) {
        fwrite(world, sizeof(world), 1, f);
        fclose(f);
        printf("World saved to %s!\n", filename);
    }
}

void loadWorld(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (f) {
        size_t read = fseek(f, 0, SEEK_END); long fsz = ftell(f); fseek(f, 0, SEEK_SET);
    if (fsz != (long)sizeof(world)) { printf("Incompatible old save size!\n"); fclose(f); return; }
    fread(world, sizeof(world), 1, f);
        fclose(f);
        if (read == 1) printf("World loaded from %s!\n", filename);
    }
}

#define MAX_ED_OBJS 128
typedef struct {
    int active;
    char name[32];
    int shape;
    vec3 pos, rot, scale, color;
} EditorObj;
EditorObj edObjs[MAX_ED_OBJS] = {0};

int edPlaying = 0;
float swordSwingTimer = 0.0f;
vec3 edSavedPos[MAX_ED_OBJS], edSavedRot[MAX_ED_OBJS];
vec3 edVel[MAX_ED_OBJS] = {0};
int edSelected = -1, edMode = 0;
char edAudit[1024] = "Click 'Run Audit' to scan objects.";

int addEditorObj(const char* label, int shape) {
    for (int i = 0; i < MAX_ED_OBJS; i++) {
        if (!edObjs[i].active) {
            memset(&edObjs[i], 0, sizeof(EditorObj));
            edObjs[i].active = 1;
            snprintf(edObjs[i].name, sizeof(edObjs[i].name), "%s_%d", label, i + 1);
            edObjs[i].shape = shape;
            edObjs[i].pos[0] = 128.0f + (i % 5) * 1.5f;
            edObjs[i].pos[1] = 12.0f;
            edObjs[i].pos[2] = 128.0f;
            edObjs[i].scale[0] = edObjs[i].scale[1] = edObjs[i].scale[2] = 1.0f;
            edObjs[i].color[0] = 0.25f; edObjs[i].color[1] = 0.70f; edObjs[i].color[2] = 1.0f;
            edSelected = i;
            return i;
        }
    }
    return -1;
}

void runEditorAudit(void) {
    int act = 0, bad = 0;
    char* p = edAudit; int rem = sizeof(edAudit);
    int w = snprintf(p, rem, "=== EDITOR INSPECTOR ===\n"); p += w; rem -= w;
    for (int i = 0; i < MAX_ED_OBJS; i++) {
        if (!edObjs[i].active) continue;
        act++;
        if (isnan(edObjs[i].pos[0]) || isinf(edObjs[i].pos[0]) || isnan(edObjs[i].scale[0])) {
            w = snprintf(p, rem, "[BROKEN] %s: Invalid NaN/Inf\n", edObjs[i].name);
            if (w > 0 && w < rem) { p += w; rem -= w; } bad++;
        }
        if (fabsf(edObjs[i].scale[0]) < 0.001f || fabsf(edObjs[i].scale[1]) < 0.001f || fabsf(edObjs[i].scale[2]) < 0.001f) {
            w = snprintf(p, rem, "[USELESS] %s: Zero scale\n", edObjs[i].name);
            if (w > 0 && w < rem) { p += w; rem -= w; } bad++;
        }
        for (int j = i + 1; j < MAX_ED_OBJS; j++) {
            if (edObjs[j].active && edObjs[i].shape == edObjs[j].shape &&
                glm_vec3_distance(edObjs[i].pos, edObjs[j].pos) < 0.01f &&
                glm_vec3_distance(edObjs[i].scale, edObjs[j].scale) < 0.01f) {
                w = snprintf(p, rem, "[USELESS] %s overlaps %s\n", edObjs[j].name, edObjs[i].name);
                if (w > 0 && w < rem) { p += w; rem -= w; } bad++;
            }
        }
    }
    snprintf(p, rem, "Active: %d | Issues: %d | RAM: 8 KB", act, bad);
}

int showInventory = 0, activeSlot = 0;
int hotbar[10] = {1, 2, 3, 13, 12, 4, 5, 6, 9, 101};

const char* getItemLabel(int id) {
    switch (id) {
        case 1: return "Grass"; case 2: return "Dirt"; case 3: return "Stone";
        case 4: return "Switch"; case 5: return "Wire"; case 6: return "Lamp";
        case 7: return "NOT Gate"; case 8: return "Wood"; case 9: return "TNT";
        case 10: return "TallGrass"; case 11: return "Leaves"; case 12: return "GlassTube";
        case 13: return "Concrete"; case 101: return "Ball"; case 102: return "GrassBox";
        case 103: return "StoneBox"; case 104: return "TNTCrate"; case 105: return "BounceBox";
        case 106: return "Chicken"; default: return "Empty";
    }
}

void equipOrUseSlot(int slot) {
    activeSlot = slot;
    int id = hotbar[slot];
    if (id >= 1 && id <= 13) selectedBlock = id;
    else if (id == 101) spawnPhysicsToy(3, 7, 12.0f);
    else if (id == 102) spawnPhysicsBox(1, 5.0f);
    else if (id == 103) spawnPhysicsBox(3, 5.0f);
    else if (id == 104) spawnPhysicsToy(3, 1, 7.0f);
    else if (id == 105) spawnPhysicsToy(3, 2, 7.0f);
    else if (id == 106) spawnPhysicsToy(3, 6, 4.0f);
}

int showSaveMenu = 0;

#define MAX_PHYS_BOXES 10000

#define MAX_PHYS_BOXES 10000

typedef struct {
    vec3 pos;
    vec3 vel;
    int active;
    int blockType;
    int toyType;
    float life;
    int sleeping;
    float sleepTimer;
} PhysicsBox;

PhysicsBox physBoxes[MAX_PHYS_BOXES] = {0};
float worldGravity = -18.0f;
int grabbedBox = -1;

int nextBoxCursor = 0;
void spawnPhysicsToy(int blockType, int toyType, float throwSpeed) {
    if (toyType == 5) {
        int sparks = 0;
        for (int k = 0; k < MAX_PHYS_BOXES; k++) if (physBoxes[k].active && physBoxes[k].toyType == 5) sparks++;
        if (sparks >= 150) return;
    }
    for (int step = 0; step < MAX_PHYS_BOXES; step++) {
        int i = (nextBoxCursor + step) % MAX_PHYS_BOXES;
        if (!physBoxes[i].active) {
            nextBoxCursor = (i + 1) % MAX_PHYS_BOXES;
            physBoxes[i].active = 1; physBoxes[i].sleeping = 0; physBoxes[i].sleepTimer = 0.0f;
            physBoxes[i].blockType = blockType;
            physBoxes[i].toyType = toyType;

            vec3 offset;
            glm_vec3_scale(camFront, 1.5f, offset);
            glm_vec3_add(camPos, offset, physBoxes[i].pos);

            glm_vec3_scale(camFront, throwSpeed, physBoxes[i].vel);
            physBoxes[i].vel[1] += 2.5f;
            return;
        }
    }
}

void spawnPhysicsBox(int type, float throwSpeed) {
    spawnPhysicsToy(type, 0, throwSpeed);
}

void detonateTNT(int tntIdx) {
    if (!physBoxes[tntIdx].active) return;
    vec3 boomPos;
    glm_vec3_copy(physBoxes[tntIdx].pos, boomPos);
    physBoxes[tntIdx].active = 0;
    if (grabbedBox == tntIdx) grabbedBox = -1;

    int cx = (int)roundf(boomPos[0]);
    int cy = (int)roundf(boomPos[1]);
    int cz = (int)roundf(boomPos[2]);
    for (int x = cx - 2; x <= cx + 2; x++) {
        for (int y = cy - 2; y <= cy + 2; y++) {
            for (int z = cz - 2; z <= cz + 2; z++) {
                if (y >= 0 && inBounds(x, y, z)) {
                    float dist = sqrtf((x-cx)*(x-cx) + (y-cy)*(y-cy) + (z-cz)*(z-cz));
                    if (dist <= 2.6f) { world[x][y][z] = 0; worldMeshDirty = 1; }
                }
            }
        }
    }

    for (int j = 0; j < MAX_PHYS_BOXES; j++) {
        if (!physBoxes[j].active || physBoxes[j].toyType >= 4) continue;
        vec3 diff;
        glm_vec3_sub(physBoxes[j].pos, boomPos, diff);
        float dist = glm_vec3_norm(diff);
        if (dist < 6.5f) { physBoxes[j].sleeping = 0; physBoxes[j].sleepTimer = 0.0f;
            if (physBoxes[j].toyType == 1 && dist < 3.5f) {
                detonateTNT(j);
            } else {
                if (dist < 0.1f) { diff[1] = 1.0f; dist = 1.0f; }
                glm_vec3_scale(diff, (6.5f - dist) * 5.0f / dist, diff);
                glm_vec3_add(physBoxes[j].vel, diff, physBoxes[j].vel);
                physBoxes[j].vel[1] += 11.0f;
            }
        }
    }

    int spawnedSparks = 0;
    int spawnedFireball = 0;
    for (int k = 0; k < MAX_PHYS_BOXES; k++) {
        if (!physBoxes[k].active) {
            if (!spawnedFireball) {
                physBoxes[k].active = 1;
                physBoxes[k].blockType = 3;
                physBoxes[k].toyType = 4;
                physBoxes[k].life = 0.35f;
                glm_vec3_copy(boomPos, physBoxes[k].pos);
                glm_vec3_zero(physBoxes[k].vel);
                spawnedFireball = 1;
            } else if (spawnedSparks < 12) {
                physBoxes[k].active = 1;
                physBoxes[k].blockType = 3;
                physBoxes[k].toyType = 5;
                physBoxes[k].life = 0.6f + (rand() % 40) * 0.01f;
                glm_vec3_copy(boomPos, physBoxes[k].pos);
                physBoxes[k].vel[0] = ((rand() % 200) - 100) * 0.14f;
                physBoxes[k].vel[1] = 5.0f + (rand() % 100) * 0.12f;
                physBoxes[k].vel[2] = ((rand() % 200) - 100) * 0.14f;
                spawnedSparks++;
            }
            if (spawnedFireball && spawnedSparks >= 12) break;
        }
    }
}

int showCodeEditor = 0;
char codeBuffer[2048] = "-- Real Lua 5.4 Scripting!\nfor i = 1, 10 do\n  spawn_toy(3, 2, 4 + i * 0.5)\nend\n";
int codeLen = 78;
char codeStatus[128] = "Lua 5.4 Ready! Try: spawn_toy, set_block, set_gravity, explode, clear, reset";

static int l_move_obj(lua_State* L) {
    if (edSelected >= 0 && edObjs[edSelected].active) {
        edObjs[edSelected].pos[0] = (float)luaL_optnumber(L, 1, edObjs[edSelected].pos[0]);
        edObjs[edSelected].pos[1] = (float)luaL_optnumber(L, 2, edObjs[edSelected].pos[1]);
        edObjs[edSelected].pos[2] = (float)luaL_optnumber(L, 3, edObjs[edSelected].pos[2]);
    }
    return 0;
}
static int l_rot_obj(lua_State* L) {
    if (edSelected >= 0 && edObjs[edSelected].active) {
        edObjs[edSelected].rot[0] = (float)luaL_optnumber(L, 1, edObjs[edSelected].rot[0]);
        edObjs[edSelected].rot[1] = (float)luaL_optnumber(L, 2, edObjs[edSelected].rot[1]);
        edObjs[edSelected].rot[2] = (float)luaL_optnumber(L, 3, edObjs[edSelected].rot[2]);
    }
    return 0;
}
static int l_scale_obj(lua_State* L) {
    if (edSelected >= 0 && edObjs[edSelected].active) {
        edObjs[edSelected].scale[0] = (float)luaL_optnumber(L, 1, edObjs[edSelected].scale[0]);
        edObjs[edSelected].scale[1] = (float)luaL_optnumber(L, 2, edObjs[edSelected].scale[1]);
        edObjs[edSelected].scale[2] = (float)luaL_optnumber(L, 3, edObjs[edSelected].scale[2]);
    }
    return 0;
}
static int l_color_obj(lua_State* L) {
    if (edSelected >= 0 && edObjs[edSelected].active) {
        edObjs[edSelected].color[0] = (float)luaL_optnumber(L, 1, edObjs[edSelected].color[0]);
        edObjs[edSelected].color[1] = (float)luaL_optnumber(L, 2, edObjs[edSelected].color[1]);
        edObjs[edSelected].color[2] = (float)luaL_optnumber(L, 3, edObjs[edSelected].color[2]);
    }
    return 0;
}
static int l_add_obj(lua_State* L) {
    int shp = (int)luaL_optinteger(L, 1, 0);
    addEditorObj(shp == 1 ? "Ball" : "Block", shp);
    return 0;
}

static int l_spawn_toy(lua_State* L) {
    int bType = (int)luaL_optinteger(L, 1, 1);
    int tType = (int)luaL_optinteger(L, 2, 0);
    float spd = (float)luaL_optnumber(L, 3, 6.0);
    spawnPhysicsToy(bType, tType, spd);
    return 0;
}

static int l_set_block(lua_State* L) {
    int x = (int)luaL_checkinteger(L, 1);
    int y = (int)luaL_checkinteger(L, 2);
    int z = (int)luaL_checkinteger(L, 3);
    int id = (int)luaL_checkinteger(L, 4);
    if (inBounds(x, y, z)) { if (y + 2 > maxWorldY) maxWorldY = y + 2; world[x][y][z] = id; worldMeshDirty = 1; }
    return 0;
}

static int l_set_gravity(lua_State* L) {
    worldGravity = (float)luaL_checknumber(L, 1);
    return 0;
}

static int l_explode(lua_State* L) {
    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (physBoxes[i].active) {
            if (physBoxes[i].toyType == 1) detonateTNT(i);
            else {
                physBoxes[i].vel[0] += ((rand() % 20) - 10);
                physBoxes[i].vel[1] += 12.0f + (rand() % 8);
                physBoxes[i].vel[2] += ((rand() % 20) - 10);
            }
        }
    }
    return 0;
}

static int l_clear(lua_State* L) {
    for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0;
    grabbedBox = -1;
    return 0;
}

void updateCircuits(void) {
    memset(powered, 0, sizeof(powered));
    static int qx[WORLD_X * WORLD_Y * WORLD_Z];
    static int qy[WORLD_X * WORLD_Y * WORLD_Z];
    static int qz[WORLD_X * WORLD_Y * WORLD_Z];
    int head = 0, tail = 0;

    for (int x = 0; x < WORLD_X; x++) {
        int scanY = (maxWorldY + 2 < WORLD_Y) ? (maxWorldY + 2) : WORLD_Y;
        for (int y = 0; y < scanY; y++) {
            for (int z = 0; z < WORLD_Z; z++) {
                if (world[x][y][z] == 4 && switchOn[x][y][z]) {
                    powered[x][y][z] = 1;
                    qx[tail] = x; qy[tail] = y; qz[tail] = z; tail++;
                }
            }
        }
    }

    int dirs[6][3] = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
    while (head < tail) {
        int cx = qx[head], cy = qy[head], cz = qz[head];
        head++;
        for (int d = 0; d < 6; d++) {
            int nx = cx + dirs[d][0], ny = cy + dirs[d][1], nz = cz + dirs[d][2];
            if (inBounds(nx, ny, nz) && !powered[nx][ny][nz]) {
                int b = world[nx][ny][nz];
                if (b == 5 || b == 6) {
                    powered[nx][ny][nz] = 1;
                    if (b == 5) {
                        qx[tail] = nx; qy[tail] = ny; qz[tail] = nz; tail++;
                    }
                }
            }
        }
    }

    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (physBoxes[i].active && physBoxes[i].toyType == 1) {
            int tx = (int)roundf(physBoxes[i].pos[0]);
            int ty = (int)roundf(physBoxes[i].pos[1]);
            int tz = (int)roundf(physBoxes[i].pos[2]);
            if ((inBounds(tx, ty, tz) && powered[tx][ty][tz]) ||
                (inBounds(tx, ty - 1, tz) && powered[tx][ty - 1][tz])) {
                detonateTNT(i);
            }
        }
    }
}

void resetWorld(void);
static int l_reset(lua_State* L) {
    resetWorld();
    return 0;
}

void runSandboxCode(const char* script) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);

    lua_register(L, "spawn_toy", l_spawn_toy);
    lua_register(L, "set_block", l_set_block);
    lua_register(L, "set_gravity", l_set_gravity);
    lua_register(L, "explode", l_explode);
    lua_register(L, "clear", l_clear);
    lua_register(L, "reset", l_reset);
    lua_register(L, "move_obj", l_move_obj); lua_register(L, "rot_obj", l_rot_obj); lua_register(L, "scale_obj", l_scale_obj); lua_register(L, "color_obj", l_color_obj); lua_register(L, "add_obj", l_add_obj);

    if (luaL_dostring(L, script) != LUA_OK) {
        const char* err = lua_tostring(L, -1);
        snprintf(codeStatus, sizeof(codeStatus), "Lua Error: %s", err ? err : "Syntax error");
    } else {
        snprintf(codeStatus, sizeof(codeStatus), "Lua script ran successfully!");
    }
    lua_close(L);
}

int showImportMenu = 0;
char importFileName[64] = "halfsword.lua";
int importNameLen = 13;

void importLuaFile(const char* fname) {
    FILE* f = fopen(fname, "rb");
    if (!f) {
        snprintf(codeStatus, sizeof(codeStatus), "Could not open %s", fname);
        return;
    }
    size_t n = fread(codeBuffer, 1, sizeof(codeBuffer) - 1, f);
    fclose(f);
    codeBuffer[n] = '\0';
    codeLen = (int)n;
    runSandboxCode(codeBuffer);
    snprintf(codeStatus, sizeof(codeStatus), "Imported & ran %s (%zu bytes)!", fname, n);
}

void exportLuaFile(const char* fname) {
    FILE* f = fopen(fname, "wb");
    if (!f) { snprintf(codeStatus, sizeof(codeStatus), "Failed to save %s", fname); return; }
    fprintf(f, "-- Exported from Limited Engine Game Editor\n");
    for (int i = 0; i < MAX_ED_OBJS; i++) {
        if (!edObjs[i].active) continue;
        fprintf(f, "add_obj(%d)\nmove_obj(%.2f, %.2f, %.2f)\nrot_obj(%.2f, %.2f, %.2f)\nscale_obj(%.2f, %.2f, %.2f)\ncolor_obj(%.2f, %.2f, %.2f)\n\n",
                edObjs[i].shape, edObjs[i].pos[0], edObjs[i].pos[1], edObjs[i].pos[2],
                edObjs[i].rot[0], edObjs[i].rot[1], edObjs[i].rot[2],
                edObjs[i].scale[0], edObjs[i].scale[1], edObjs[i].scale[2],
                edObjs[i].color[0], edObjs[i].color[1], edObjs[i].color[2]);
    }
    fclose(f);
    snprintf(codeStatus, sizeof(codeStatus), "Exported scene to %s!", fname);
}

unsigned int customObjVAO = 0, customObjVBO = 0;
int customObjVertCount = 0;

void loadBlenderOBJCompressed(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) { snprintf(codeStatus, sizeof(codeStatus), "Failed to open .obj: %s", path); return; }

    static float rawV[65536][3];
    static int rawF[65536][3];
    int vCnt = 0, fCnt = 0;
    char line[512];

    while (fgets(line, sizeof(line), f)) {
        if (line[0] == 'v' && (line[1] == ' ' || line[1] == '\t')) {
            if (vCnt < 65536 && sscanf(line + 2, "%f %f %f", &rawV[vCnt][0], &rawV[vCnt][1], &rawV[vCnt][2]) == 3) {
                vCnt++;
            }
        } else if (line[0] == 'f' && (line[1] == ' ' || line[1] == '\t')) {
            int idx[16], n = 0;
            char* tok = strtok(line + 2, " \t\r\n");
            while (tok && n < 16) {
                int vi = atoi(tok);
                if (vi < 0) vi = vCnt + vi; else vi = vi - 1;
                if (vi >= 0 && vi < vCnt) idx[n++] = vi;
                tok = strtok(NULL, " \t\r\n");
            }
            for (int t = 1; t + 1 < n && fCnt < 65536; t++) {
                rawF[fCnt][0] = idx[0];
                rawF[fCnt][1] = idx[t];
                rawF[fCnt][2] = idx[t + 1];
                fCnt++;
            }
        }
    }
    fclose(f);
    if (vCnt == 0 || fCnt == 0) { snprintf(codeStatus, sizeof(codeStatus), "Empty/invalid .obj mesh!"); return; }

    // Auto-center & normalize scale to 1.0 unit
    float minX = 1e9f, minY = 1e9f, minZ = 1e9f, maxX = -1e9f, maxY = -1e9f, maxZ = -1e9f;
    for (int i = 0; i < vCnt; i++) {
        if (rawV[i][0] < minX) minX = rawV[i][0]; if (rawV[i][0] > maxX) maxX = rawV[i][0];
        if (rawV[i][1] < minY) minY = rawV[i][1]; if (rawV[i][1] > maxY) maxY = rawV[i][1];
        if (rawV[i][2] < minZ) minZ = rawV[i][2]; if (rawV[i][2] > maxZ) maxZ = rawV[i][2];
    }
    float cx = (minX + maxX) * 0.5f, cy = (minY + maxY) * 0.5f, cz = (minZ + maxZ) * 0.5f;
    float span = maxX - minX;
    if (maxY - minY > span) span = maxY - minY;
    if (maxZ - minZ > span) span = maxZ - minZ;
    if (span < 0.0001f) span = 1.0f;

    // Compress any mesh down to <= 256 triangles (768 vertices = 15 KB VRAM!)
    int outTris = (fCnt > 256) ? 256 : fCnt;
    float step = (float)fCnt / (float)outTris;
    float gpuBuf[256 * 3 * 5];
    int outFloats = 0;
    float uvs[3][2] = {{0.0625f, 0.0f}, {0.09375f, 0.0f}, {0.09375f, 0.03125f}};

    for (int t = 0; t < outTris; t++) {
        int fi = (int)(t * step);
        if (fi >= fCnt) fi = fCnt - 1;
        for (int k = 0; k < 3; k++) {
            int vi = rawF[fi][k];
            gpuBuf[outFloats++] = (rawV[vi][0] - cx) / span;
            gpuBuf[outFloats++] = (rawV[vi][1] - cy) / span;
            gpuBuf[outFloats++] = (rawV[vi][2] - cz) / span;
            gpuBuf[outFloats++] = uvs[k][0];
            gpuBuf[outFloats++] = uvs[k][1];
        }
    }

    if (customObjVAO == 0) {
        glGenVertexArrays(1, &customObjVAO);
        glGenBuffers(1, &customObjVBO);
    }
    glBindVertexArray(customObjVAO);
    glBindBuffer(GL_ARRAY_BUFFER, customObjVBO);
    glBufferData(GL_ARRAY_BUFFER, outFloats * sizeof(float), gpuBuf, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0); glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float))); glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    customObjVertCount = outTris * 3;
    int idx = addEditorObj("Blender256", 2);
    if (idx != -1) {
        edObjs[idx].color[0] = 1.4f; edObjs[idx].color[1] = 1.4f; edObjs[idx].color[2] = 1.5f;
    }
    snprintf(codeStatus, sizeof(codeStatus), "Imported Blender .obj: %d tris -> compressed to %d tris (15KB VRAM)!", fCnt, outTris);
}

void browseAndImportOBJ(void) {
    FILE* pipe = popen("zenity --file-selection --title='Select Blender .obj Model (256-Tri Compressor)' --file-filter='*.obj' 2>/dev/null", "r");
    if (pipe) {
        char path[512] = {0};
        if (fgets(path, sizeof(path), pipe) != NULL) {
            size_t l = strlen(path);
            while (l > 0 && (path[l-1] == '\n' || path[l-1] == '\r')) path[--l] = '\0';
            if (l > 0) loadBlenderOBJCompressed(path);
        }
        pclose(pipe);
    }
}

void browseAndImportLua(void) {
    FILE* pipe = popen("zenity --file-selection --title='Select a .lua Script to Import' --file-filter='*.lua' 2>/dev/null", "r");
    if (pipe) {
        char path[512] = {0};
        if (fgets(path, sizeof(path), pipe) != NULL) {
            size_t l = strlen(path);
            while (l > 0 && (path[l-1] == '\n' || path[l-1] == '\r')) path[--l] = '\0';
            if (l > 0) importLuaFile(path);
        }
        pclose(pipe);
    }
}

void playRetroSound(int type) {
    if (!soundEnabled) return;
    FILE* p = popen("aplay -q -f U8 -r 11025 -c 1 2>/dev/null &", "w");
    if (!p) return;
    int samples = (type == 3) ? 4500 : ((type == 2) ? 2200 : 1100);
    unsigned char buf[4500];
    for (int i = 0; i < samples; i++) {
        float t = (float)i / 11025.0f;
        float env = 1.0f - ((float)i / (float)samples);
        float freq = (type == 0) ? (260.0f + t * 520.0f) : ((type == 1) ? (480.0f - t * 320.0f) : ((type == 2) ? (190.0f - t * 140.0f) : ((type == 3) ? (95.0f - t * 60.0f) : (620.0f - t * 200.0f))));
        float wave = sinf(6.28318f * freq * t);
        if (type == 2 || type == 3) wave += ((rand() % 200) - 100) * 0.008f;
        int val = 128 + (int)(wave * 95.0f * env);
        buf[i] = (unsigned char)(val < 0 ? 0 : (val > 255 ? 255 : val));
    }
    fwrite(buf, 1, samples, p);
    pclose(p);
}

void tryGrabPhysicsBox(void) {
    float bestDist = 6.0f;
    grabbedBox = -1;

    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (!physBoxes[i].active) continue;

        vec3 toBox;
        glm_vec3_sub(physBoxes[i].pos, camPos, toBox);
        float dist = glm_vec3_norm(toBox);

        if (dist < bestDist && dist > 0.1f) {
            glm_vec3_normalize(toBox);
            float alignment = glm_vec3_dot(camFront, toBox);
            if (alignment > 0.92f) {
                bestDist = dist;
                grabbedBox = i;
            }
        }
    }
}

void updatePhysics(float dt) {
    if (dt > 0.05f) dt = 0.05f;

    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (!physBoxes[i].active) continue;

        if (physBoxes[i].toyType == 6) { // Chicken AI: wanders and hops around!
            physBoxes[i].life -= dt;
            if (physBoxes[i].life <= 0.0f) {
                float ang = (rand() % 360) * 0.01745f;
                float spd = 1.8f + (rand() % 15) * 0.1f;
                physBoxes[i].vel[0] = cosf(ang) * spd;
                physBoxes[i].vel[2] = sinf(ang) * spd;
                if (fabsf(physBoxes[i].vel[1]) < 0.2f) physBoxes[i].vel[1] = 4.8f; // Hop!
                physBoxes[i].life = 1.2f + (rand() % 20) * 0.1f;
            }
        }
        if (physBoxes[i].toyType == 4 || physBoxes[i].toyType == 5) {
            physBoxes[i].life -= dt;
            if (physBoxes[i].life <= 0.0f) {
                physBoxes[i].active = 0;
                continue;
            }
            if (physBoxes[i].toyType == 5) {
                physBoxes[i].vel[1] += worldGravity * 0.6f * dt;
                glm_vec3_muladds(physBoxes[i].vel, dt, physBoxes[i].pos);
            }
            continue;
        }

        if (i == grabbedBox) {
            vec3 holdOffset, targetPos, pullDir;
            glm_vec3_scale(camFront, 2.5f, holdOffset);
            glm_vec3_add(camPos, holdOffset, targetPos);

            glm_vec3_sub(targetPos, physBoxes[i].pos, pullDir);
            glm_vec3_scale(pullDir, 15.0f, physBoxes[i].vel);
            physBoxes[i].sleeping = 0;
            physBoxes[i].sleepTimer = 0.0f;
        } else {
            if (physBoxes[i].sleeping) continue;
            if (physBoxes[i].toyType != 3) {

            physBoxes[i].vel[1] += worldGravity * dt;
        }

        float bounce = (physBoxes[i].toyType == 2) ? -0.95f : ((physBoxes[i].toyType == 7) ? -0.35f : -0.45f);

        physBoxes[i].pos[0] += physBoxes[i].vel[0] * dt;
        int gx = (int)roundf(physBoxes[i].pos[0]);
        int gy = (int)roundf(physBoxes[i].pos[1]);
        int gz = (int)roundf(physBoxes[i].pos[2]);
        if (inBounds(gx, gy, gz) && (world[gx][gy][gz] != 0 && world[gx][gy][gz] != 10 && !(world[gx][gy][gz] == 12 && physBoxes[i].toyType == 7))) {
            if (physBoxes[i].toyType == 1 && i != grabbedBox && fabsf(physBoxes[i].vel[0]) > 8.5f) {
                detonateTNT(i);
                continue;
            }
            physBoxes[i].pos[0] -= physBoxes[i].vel[0] * dt;
            physBoxes[i].vel[0] *= (i == grabbedBox) ? 0.0f : bounce;
        }

        {
            int tx = (int)roundf(physBoxes[i].pos[0]), ty = (int)roundf(physBoxes[i].pos[1]), tz = (int)roundf(physBoxes[i].pos[2]);
            if (physBoxes[i].toyType == 7 && inBounds(tx, ty, tz) && world[tx][ty][tz] == 12) {
                physBoxes[i].vel[0] += ((float)tx - physBoxes[i].pos[0]) * 16.0f * dt;
                physBoxes[i].vel[2] += ((float)tz - physBoxes[i].pos[2]) * 16.0f * dt;
                physBoxes[i].vel[0] *= 0.94f;
                physBoxes[i].vel[2] *= 0.94f;
            }
        }
        physBoxes[i].pos[1] += physBoxes[i].vel[1] * dt;
        gx = (int)roundf(physBoxes[i].pos[0]);
        gy = (int)roundf(physBoxes[i].pos[1] - 0.25f);
        gz = (int)roundf(physBoxes[i].pos[2]);
        if (inBounds(gx, gy, gz) && (world[gx][gy][gz] != 0 && world[gx][gy][gz] != 10 && !(world[gx][gy][gz] == 12 && physBoxes[i].toyType == 7))) {
            if (physBoxes[i].toyType == 1 && i != grabbedBox && fabsf(physBoxes[i].vel[1]) > 8.5f) {
                detonateTNT(i);
                continue;
            }
            if (physBoxes[i].vel[1] <= 0.0f) {
                physBoxes[i].pos[1] = (float)gy + 0.75f;
            } else {
                physBoxes[i].pos[1] -= physBoxes[i].vel[1] * dt;
            }

            if (i == grabbedBox) {
                physBoxes[i].vel[1] = 0.0f;
            } else {
                physBoxes[i].vel[1] *= bounce;
                float drag = (physBoxes[i].toyType == 7) ? 0.992f : 0.85f;
                physBoxes[i].vel[0] *= drag;
                physBoxes[i].vel[2] *= drag;
                if (fabsf(physBoxes[i].vel[1]) < 0.8f) physBoxes[i].vel[1] = 0.0f;
            }
        }

        physBoxes[i].pos[2] += physBoxes[i].vel[2] * dt;
        gx = (int)roundf(physBoxes[i].pos[0]);
        gy = (int)roundf(physBoxes[i].pos[1]);
        gz = (int)roundf(physBoxes[i].pos[2]);
        if (inBounds(gx, gy, gz) && (world[gx][gy][gz] != 0 && world[gx][gy][gz] != 10 && !(world[gx][gy][gz] == 12 && physBoxes[i].toyType == 7))) {
            if (physBoxes[i].toyType == 1 && i != grabbedBox && fabsf(physBoxes[i].vel[2]) > 8.5f) {
                detonateTNT(i);
                continue;
            }
            physBoxes[i].pos[2] -= physBoxes[i].vel[2] * dt;
            physBoxes[i].vel[2] *= (i == grabbedBox) ? 0.0f : bounce;
        }

            if (physBoxes[i].toyType == 0 || physBoxes[i].toyType == 1) {
                float spdSq = physBoxes[i].vel[0]*physBoxes[i].vel[0] + physBoxes[i].vel[1]*physBoxes[i].vel[1] + physBoxes[i].vel[2]*physBoxes[i].vel[2];
                if (spdSq < 0.02f) {
                    physBoxes[i].sleepTimer += dt;
                    if (physBoxes[i].sleepTimer >= 0.6f) {
                        glm_vec3_zero(physBoxes[i].vel);
                        physBoxes[i].sleeping = 1;
                    }
                } else {
                    physBoxes[i].sleepTimer = 0.0f;
                }
            }
        }

        if (physBoxes[i].pos[1] < -10.0f) {
            physBoxes[i].active = 0;
        }
    }

    static int gridHead[128][128];
    static int gridNext[MAX_PHYS_BOXES];
    memset(gridHead, -1, sizeof(gridHead));
    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (!physBoxes[i].active || physBoxes[i].toyType >= 4) continue;
        int gx = ((int)floorf(physBoxes[i].pos[0])) & 127;
        int gz = ((int)floorf(physBoxes[i].pos[2])) & 127;
        gridNext[i] = gridHead[gx][gz];
        gridHead[gx][gz] = i;
    }

    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (!physBoxes[i].active || physBoxes[i].toyType >= 4) continue;
        int cx = (int)floorf(physBoxes[i].pos[0]);
        int cz = (int)floorf(physBoxes[i].pos[2]);
        for (int ox = -1; ox <= 1; ox++) {
            for (int oz = -1; oz <= 1; oz++) {
                int j = gridHead[(cx + ox) & 127][(cz + oz) & 127];
                while (j != -1) {
                    if (j > i) {
                        if (!(physBoxes[i].sleeping && physBoxes[j].sleeping)) {
                            float dx = physBoxes[j].pos[0] - physBoxes[i].pos[0];
                            float dy = physBoxes[j].pos[1] - physBoxes[i].pos[1];
                            float dz = physBoxes[j].pos[2] - physBoxes[i].pos[2];
                            float overlapX = 0.5f - fabsf(dx);
                            float overlapY = 0.5f - fabsf(dy);
                            float overlapZ = 0.5f - fabsf(dz);
                            if (overlapX > 0.0f && overlapY > 0.0f && overlapZ > 0.0f) {
                                physBoxes[i].sleeping = 0; physBoxes[i].sleepTimer = 0.0f;
                                physBoxes[j].sleeping = 0; physBoxes[j].sleepTimer = 0.0f;
                                if (overlapY < overlapX && overlapY < overlapZ) {
                                    if (physBoxes[i].pos[1] > physBoxes[j].pos[1]) {
                                        if (i != grabbedBox) physBoxes[i].pos[1] += overlapY;
                                        physBoxes[i].vel[1] = 0.0f;
                                    } else {
                                        if (j != grabbedBox) physBoxes[j].pos[1] += overlapY;
                                        physBoxes[j].vel[1] = 0.0f;
                                    }
                                } else if (overlapX < overlapZ) {
                                    float push = (dx >= 0 ? overlapX : -overlapX) * 0.5f;
                                    if (i != grabbedBox) physBoxes[i].pos[0] -= push;
                                    if (j != grabbedBox) physBoxes[j].pos[0] += push;
                                } else {
                                    float push = (dz >= 0 ? overlapZ : -overlapZ) * 0.5f;
                                    if (i != grabbedBox) physBoxes[i].pos[2] -= push;
                                    if (j != grabbedBox) physBoxes[j].pos[2] += push;
                                }
                            }
                        }
                    }
                    j = gridNext[j];
                }
            }
        }
    }
}

int saveExists(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (f) {
        fclose(f);
        return 1;
    }
    return 0;
}

void generateWorld(int mode, unsigned int seed) {
    memset(world, 0, sizeof(world));
    memset(switchOn, 0, sizeof(switchOn));
    memset(powered, 0, sizeof(powered));
    srand(seed);
    for (int x = 0; x < WORLD_X; x++) {
        for (int z = 0; z < WORLD_Z; z++) {
            int topY = 7; // Flat world sits at 8 layers (y = 0..7)
            if (mode == 1) {
                // 12-layer base (y = 0..11) + hills climbing up to 16 layers above (up to y = 27)
                float h = (sinf(x * 0.045f + seed * 0.01f) + 1.0f) * 3.5f
                        + (cosf(z * 0.045f - seed * 0.01f) + 1.0f) * 3.5f
                        + sinf((x + z) * 0.11f) * 2.0f;
                topY = 11 + (int)roundf(h);
                if (topY < 8)  topY = 8;
                if (topY > 27) topY = 27;
            }
            for (int y = 0; y <= topY - 3; y++) world[x][y][z] = 3;
            world[x][topY - 2][z] = 2;
            world[x][topY - 1][z] = 2;
            world[x][topY][z] = 1;
            if (mode == 1 && x > 4 && x < WORLD_X - 5 && z > 4 && z < WORLD_Z - 5) {
                int r = rand() % 1000;
                if (r < 6 && topY + 6 < WORLD_Y) {
                    for (int ty = 1; ty <= 4; ty++) world[x][topY + ty][z] = 8;
                    for (int lx = -2; lx <= 2; lx++)
                        for (int lz = -2; lz <= 2; lz++)
                            for (int ly = 3; ly <= 5; ly++)
                                if (inBounds(x+lx, topY+ly, z+lz) && abs(lx) + abs(lz) + abs(ly - 4) <= 3 && world[x+lx][topY+ly][z+lz] == 0)
                                    world[x+lx][topY+ly][z+lz] = 11;
                } else if (r < 95 && topY + 1 < WORLD_Y) {
                    world[x][topY + 1][z] = 10;
                }
            }
        }
    }
    if (mode == 1) {
        for (int w = 0; w < 45; w++) {
            float wx = 12.0f + (rand() % (WORLD_X - 24));
            float wz = 12.0f + (rand() % (WORLD_Z - 24));
            float wy = (w < 7) ? 13.0f : (3.0f + (rand() % 8));
            float wyaw = (rand() % 360) * 0.01745f;
            float wpitch = (w < 7) ? -0.45f : (((rand() % 100) - 50) * 0.006f);
            int steps = 45 + (rand() % 45);
            for (int st = 0; st < steps; st++) {
                float rad = 2.1f + (rand() % 10) * 0.1f;
                int rCeil = (int)ceilf(rad);
                for (int dx = -rCeil; dx <= rCeil; dx++)
                    for (int dy = -rCeil; dy <= rCeil; dy++)
                        for (int dz = -rCeil; dz <= rCeil; dz++) {
                            int bx = (int)roundf(wx) + dx, by = (int)roundf(wy) + dy, bz = (int)roundf(wz) + dz;
                            if (by >= 2 && by < WORLD_Y - 1 && inBounds(bx, by, bz) && dx*dx + dy*dy + dz*dz <= rad*rad)
                                if (world[bx][by][bz] != 8 && world[bx][by][bz] != 11) world[bx][by][bz] = 0;
                        }
                wx += cosf(wyaw) * cosf(wpitch) * 1.3f; wy += sinf(wpitch) * 1.1f; wz += sinf(wyaw) * cosf(wpitch) * 1.3f;
                if (wy < 3.0f) { wy = 3.0f; wpitch = fabsf(wpitch); }
                if (wy > 24.0f) wpitch = -0.35f;
                wyaw += ((rand() % 100) - 50) * 0.012f; wpitch += ((rand() % 100) - 50) * 0.006f;
                if (wpitch > 0.5f) wpitch = 0.5f;
                if (wpitch < -0.6f) wpitch = -0.6f;
            }
        }
    }
    for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0;
    if (mode == 1) {
        for (int w = 0; w < 18; w++) {
            float wx = 12.0f + (rand() % (WORLD_X - 24));
            float wz = 12.0f + (rand() % (WORLD_Z - 24));
            float wy = (w < 7) ? 13.0f : (3.0f + (rand() % 8));
            float wyaw = (rand() % 360) * 0.01745f;
            float wpitch = (w < 7) ? -0.45f : (((rand() % 100) - 50) * 0.006f);
            int steps = 45 + (rand() % 45);
            for (int st = 0; st < steps; st++) {
                float rad = 2.1f + (rand() % 10) * 0.1f;
                int rCeil = (int)ceilf(rad);
                for (int dx = -rCeil; dx <= rCeil; dx++)
                    for (int dy = -rCeil; dy <= rCeil; dy++)
                        for (int dz = -rCeil; dz <= rCeil; dz++) {
                            int bx = (int)roundf(wx) + dx, by = (int)roundf(wy) + dy, bz = (int)roundf(wz) + dz;
                            if (by >= 2 && by < WORLD_Y - 1 && inBounds(bx, by, bz) && dx*dx + dy*dy + dz*dz <= rad*rad)
                                if (world[bx][by][bz] != 8 && world[bx][by][bz] != 11) world[bx][by][bz] = 0;
                        }
                wx += cosf(wyaw) * cosf(wpitch) * 1.3f; wy += sinf(wpitch) * 1.1f; wz += sinf(wyaw) * cosf(wpitch) * 1.3f;
                if (wy < 3.0f) { wy = 3.0f; wpitch = fabsf(wpitch); }
                if (wy > 16.0f) wpitch = -0.35f;
                wyaw += ((rand() % 100) - 50) * 0.012f; wpitch += ((rand() % 100) - 50) * 0.006f;
                if (wpitch > 0.5f) wpitch = 0.5f;
                if (wpitch < -0.6f) wpitch = -0.6f;
            }
        }
    }
    if (mode == 1) {
        for (int c = 0; c < 120; c++) {
            physBoxes[c].active = 1;
            physBoxes[c].blockType = 3;
            physBoxes[c].toyType = 6;
            physBoxes[c].life = (c % 5) * 0.4f;
            physBoxes[c].pos[0] = 24.0f + (rand() % 208);
            physBoxes[c].pos[1] = 28.0f;
            physBoxes[c].pos[2] = 24.0f + (rand() % 208);
            glm_vec3_zero(physBoxes[c].vel);
        }
    }
    camPos[0] = 128.0f; camPos[1] = 26.0f; camPos[2] = 140.0f;
    worldMeshDirty = 1;
}
void resetWorld(void) { generateWorld(newWorldType, (unsigned int)atoi(newWorldSeedStr)); }


void rebuildSingleChunk(int cx, int cz) {
    if (!chunksInitialized) {
        for (int i = 0; i < CHUNKS_X; i++)
            for (int j = 0; j < CHUNKS_Z; j++) {
                glGenVertexArrays(1, &chunkVAO[i][j]);
                glGenBuffers(1, &chunkVBO[i][j]);
                glBindVertexArray(chunkVAO[i][j]);
                glBindBuffer(GL_ARRAY_BUFFER, chunkVBO[i][j]);
                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0); glEnableVertexAttribArray(0);
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); glEnableVertexAttribArray(1);
                glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float))); glEnableVertexAttribArray(2);
            }
        chunksInitialized = 1;
    }
    int vCount = 0;
    int x0 = cx * CHUNK_SIZE, x1 = x0 + CHUNK_SIZE;
    int z0 = cz * CHUNK_SIZE, z1 = z0 + CHUNK_SIZE;
    static const float fp[6][6][3] = {
        {{-0.5f,-0.5f,-0.5f},{ 0.5f,-0.5f,-0.5f},{ 0.5f, 0.5f,-0.5f},{ 0.5f, 0.5f,-0.5f},{-0.5f, 0.5f,-0.5f},{-0.5f,-0.5f,-0.5f}},
        {{-0.5f,-0.5f, 0.5f},{ 0.5f,-0.5f, 0.5f},{ 0.5f, 0.5f, 0.5f},{ 0.5f, 0.5f, 0.5f},{-0.5f, 0.5f, 0.5f},{-0.5f,-0.5f, 0.5f}},
        {{-0.5f,-0.5f,-0.5f},{-0.5f,-0.5f, 0.5f},{-0.5f, 0.5f, 0.5f},{-0.5f, 0.5f, 0.5f},{-0.5f, 0.5f,-0.5f},{-0.5f,-0.5f,-0.5f}},
        {{ 0.5f,-0.5f,-0.5f},{ 0.5f,-0.5f, 0.5f},{ 0.5f, 0.5f, 0.5f},{ 0.5f, 0.5f, 0.5f},{ 0.5f, 0.5f,-0.5f},{ 0.5f,-0.5f,-0.5f}},
        {{-0.5f,-0.5f,-0.5f},{ 0.5f,-0.5f,-0.5f},{ 0.5f,-0.5f, 0.5f},{ 0.5f,-0.5f, 0.5f},{-0.5f,-0.5f, 0.5f},{-0.5f,-0.5f,-0.5f}},
        {{-0.5f, 0.5f,-0.5f},{ 0.5f, 0.5f,-0.5f},{ 0.5f, 0.5f, 0.5f},{ 0.5f, 0.5f, 0.5f},{-0.5f, 0.5f, 0.5f},{-0.5f, 0.5f,-0.5f}}
    };
    static const int fd[6][3] = {{0,0,-1},{0,0,1},{-1,0,0},{1,0,0},{0,-1,0},{0,1,0}};
    static const float fuv[6][2] = {{0,1},{1,1},{1,0},{1,0},{0,0},{0,1}};

    for (int x = x0; x < x1; x++) {
        for (int y = 0; y < WORLD_Y; y++) {
            for (int z = z0; z < z1; z++) {
                int type = world[x][y][z];
                if (type == 0) continue;
                float r = 1.0f, g = 1.0f, b = 1.0f;
                if (type == 4) { if (switchOn[x][y][z]) { r=0.2f; g=1.8f; b=0.3f; } else { r=1.1f; g=0.2f; b=0.2f; } }
                else if (type == 5) { if (powered[x][y][z])  { r=2.0f; g=0.25f; b=0.1f; } else { r=0.45f; g=0.12f; b=0.12f; } }
                else if (type == 6) { if (powered[x][y][z])  { r=2.0f; g=1.8f; b=0.3f; } else { r=0.35f; g=0.35f; b=0.4f; } }
                else if (type == 7) { if (powered[x][y][z])  { r=0.2f; g=1.6f; b=2.0f; } else { r=0.25f; g=0.15f; b=0.45f; } }
                else if (type == 8) { r = 0.85f; g = 0.55f; b = 0.28f; }
                else if (type == 9) { r = 1.0f; g = 1.0f; b = 1.0f; }
                else if (type == 10){ r = 1.0f; g = 1.0f; b = 1.0f; }
                else if (type == 12){ r = 1.0f; g = 1.0f; b = 1.0f; }
                else if (type == 13){ r = 1.0f; g = 1.0f; b = 1.0f; }
                float sh = isInShadow(x, y, z) ? 0.55f : 1.0f;
                r *= sh; g *= sh; b *= sh;

                if (type == 10) {
                    if (vCount + 12 >= 262144) goto done_mesh;
                    float u0 = 10 * 0.03125f, u1 = u0 + 0.03125f, v0 = 0.0f, v1 = 0.03125f;
                    float cr[12][5] = {
                        {-0.35f,-0.5f,-0.35f,u0,v1},{ 0.35f,-0.5f, 0.35f,u1,v1},{ 0.35f, 0.35f, 0.35f,u1,v0},
                        { 0.35f, 0.35f, 0.35f,u1,v0},{-0.35f, 0.35f,-0.35f,u0,v0},{-0.35f,-0.5f,-0.35f,u0,v1},
                        {-0.35f,-0.5f, 0.35f,u0,v1},{ 0.35f,-0.5f,-0.35f,u1,v1},{ 0.35f, 0.35f,-0.35f,u1,v0},
                        { 0.35f, 0.35f,-0.35f,u1,v0},{-0.35f, 0.35f, 0.35f,u0,v0},{-0.35f,-0.5f, 0.35f,u0,v1}
                    };
                    for (int k = 0; k < 12; k++) {
                        int idx = vCount * 8;
                        chunkScratch[idx]=x+cr[k][0]; chunkScratch[idx+1]=y+cr[k][1]; chunkScratch[idx+2]=z+cr[k][2];
                        chunkScratch[idx+3]=cr[k][3]; chunkScratch[idx+4]=cr[k][4];
                        chunkScratch[idx+5]=r; chunkScratch[idx+6]=g; chunkScratch[idx+7]=b;
                        vCount++;
                    }
                    continue;
                }
                for (int f = 0; f < 6; f++) {
                    int nx = x + fd[f][0], ny = y + fd[f][1], nz = z + fd[f][2];
                    if (inBounds(nx, ny, nz) && (world[nx][ny][nz] != 0 && world[nx][ny][nz] != 10 && world[nx][ny][nz] != 11 && world[nx][ny][nz] != 12)) continue;
                    if (vCount + 6 >= 262144) goto done_mesh;
                    int tile = 2;
                    if (type == 1) tile = (f == 5) ? 0 : ((f == 4) ? 1 : 3);
                    else if (type == 9) tile = (f == 4 || f == 5) ? 12 : 9;
                    else if (type == 9) tile = (f == 4 || f == 5) ? 12 : 9;
                    else if (type == 2 || type == 8) tile = 1;
                    else if (type == 11) tile = 11;
                    else if (type == 12) tile = 13;
                    else if (type == 13) tile = 14;
                    float u0 = tile * 0.03125f, u1 = u0 + 0.03125f;
                    int occ = 0;
                    for (int ox = -1; ox <= 1; ox++)
                        for (int oz = -1; oz <= 1; oz++)
                            if ((ox || oz) && inBounds(nx+ox, ny, nz+oz) && world[nx+ox][ny][nz+oz] != 0 && world[nx+ox][ny][nz+oz] != 10 && world[nx+ox][ny][nz+oz] != 11 && world[nx+ox][ny][nz+oz] != 12) occ++;
                    float ao = 1.0f - (occ * 0.045f);
                    for (int k = 0; k < 6; k++) {
                        int idx = vCount * 8;
                        chunkScratch[idx]   = x + fp[f][k][0];
                        chunkScratch[idx+1] = y + fp[f][k][1];
                        chunkScratch[idx+2] = z + fp[f][k][2];
                        chunkScratch[idx+3] = fuv[k][0] ? u1 : u0;
                        chunkScratch[idx+4] = fuv[k][1] ? 0.03125f : 0.0f;
                        chunkScratch[idx+5] = r * ao; chunkScratch[idx+6] = g * ao; chunkScratch[idx+7] = b * ao;
                        vCount++;
                    }
                }
            }
        }
    }
done_mesh:
    chunkVertCount[cx][cz] = vCount;
    glBindVertexArray(chunkVAO[cx][cz]);
    glBindBuffer(GL_ARRAY_BUFFER, chunkVBO[cx][cz]);
    glBufferData(GL_ARRAY_BUFFER, vCount * 8 * sizeof(float), chunkScratch, GL_DYNAMIC_DRAW);
    chunkDirty[cx][cz] = 0;
}

void rebuildWorldMesh(void) {
    for (int cx = 0; cx < CHUNKS_X; cx++)
        for (int cz = 0; cz < CHUNKS_Z; cz++)
            rebuildSingleChunk(cx, cz);
    worldMeshDirty = 0;
}

int main(void) {
    if (!glfwInit()) {
        printf("Failed to initialize GLFW\n");
        return -1;
    }
   
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4); 

    GLFWwindow* window = glfwCreateWindow(1920, 1080, "Limited Engine (Beta 0.3)", NULL, NULL);
    if (!window) {
        printf("Failed to create window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

      glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize GLAD\n");
        return -1;
    }
glEnable(GL_DEPTH_TEST);
glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    struct nk_glfw glfw = {0};
    struct nk_context *ctx = nk_glfw3_init(&glfw, window, NK_GLFW3_INSTALL_CALLBACKS);
    struct nk_font_atlas *atlas;
    nk_glfw3_font_stash_begin(&glfw, &atlas);
    nk_glfw3_font_stash_end(&glfw);

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        printf("VERTEX SHADER ERROR:\n%s\n", infoLog);
    }

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

  glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        printf("FRAGMENT SHADER ERROR:\n%s\n", infoLog);
    }

    glBindVertexArray(0);
    glBindVertexArray(0);

    unsigned int rtVS = glCreateShader(GL_VERTEX_SHADER);
    const char* rtVSSrc = "#version 330 core\nlayout(location=0) in vec2 aP; out vec2 TexCoord; void main(){ TexCoord=aP*0.5+0.5; gl_Position=vec4(aP,0.0,1.0); }\n";
    glShaderSource(rtVS, 1, &rtVSSrc, NULL); glCompileShader(rtVS);
    unsigned int rtFS = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(rtFS, 1, &realRTFragSrc, NULL); glCompileShader(rtFS);
    unsigned int realRTProg = glCreateProgram();
    glAttachShader(realRTProg, rtVS); glAttachShader(realRTProg, rtFS); glLinkProgram(realRTProg);
    { int ok = 0; char log[512]; glGetShaderiv(rtFS, GL_COMPILE_STATUS, &ok);
      if (!ok) { glGetShaderInfoLog(rtFS, 512, NULL, log); printf("RT SHADER ERROR: %s\n", log); }
      else printf("RX 5600 XT Per-Pixel Ray Tracer Shader Compiled OK!\n"); }
    float quadV[] = {-1,-1, 1,-1, 1,1, -1,-1, 1,1, -1,1};
    unsigned int rtQuadVAO, rtQuadVBO;
    glGenVertexArrays(1, &rtQuadVAO); glGenBuffers(1, &rtQuadVBO);
    glBindVertexArray(rtQuadVAO); glBindBuffer(GL_ARRAY_BUFFER, rtQuadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadV), quadV, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0); glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    float mainBuf[2048 * 5];
    int baseFloats = sizeof(vertices) / sizeof(float);
    memcpy(mainBuf, vertices, sizeof(vertices));
    int sv = baseFloats, rings = 16, sectors = 16;
    for (int r = 0; r < rings; r++) {
        float y0 = cosf((float)r / rings * 3.1415926f) * 0.36f;
        float y1 = cosf((float)(r + 1) / rings * 3.1415926f) * 0.36f;
        float r0 = sinf((float)r / rings * 3.1415926f) * 0.36f;
        float r1 = sinf((float)(r + 1) / rings * 3.1415926f) * 0.36f;
        for (int sec = 0; sec < sectors; sec++) {
            float a0 = (float)sec / sectors * 6.2831853f;
            float a1 = (float)(sec + 1) / sectors * 6.2831853f;
            float p[4][3] = {{r0*cosf(a0),y0,r0*sinf(a0)},{r0*cosf(a1),y0,r0*sinf(a1)},{r1*cosf(a1),y1,r1*sinf(a1)},{r1*cosf(a0),y1,r1*sinf(a0)}};
            float uv[4][2] = {{0.0625f,0.0f},{0.09375f,0.0f},{0.09375f,0.03125f},{0.0625f,0.03125f}};
            int tri[6] = {0,1,2,0,2,3};
            if (sv + 30 <= 2048 * 5) for (int k = 0; k < 6; k++) {
                mainBuf[sv++] = p[tri[k]][0]; mainBuf[sv++] = p[tri[k]][1]; mainBuf[sv++] = p[tri[k]][2];
                mainBuf[sv++] = uv[tri[k]][0]; mainBuf[sv++] = uv[tri[k]][1];
            }
        }
    }
    int sphereStartVert = baseFloats / 5;
    int sphereVertCount = (sv - baseFloats) / 5;
    glBufferData(GL_ARRAY_BUFFER, sv * sizeof(float), mainBuf, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);

glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
glEnableVertexAttribArray(1);
    glVertexAttrib3f(2, 1.0f, 1.0f, 1.0f);
    glGenVertexArrays(1, &worldVAO); glGenBuffers(1, &worldVBO);
    glBindVertexArray(worldVAO); glBindBuffer(GL_ARRAY_BUFFER, worldVBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0); glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float))); glEnableVertexAttribArray(2);

    unsigned char* atlasData = calloc(512 * 512 * 4, 1);
    setTileColor(atlasData, 0, 0,  60, 180,  75);
    setTileColor(atlasData, 1, 0, 130,  90,  50);
    setTileColor(atlasData, 2, 0, 135, 135, 140);

 unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int imgW, imgH, imgChannels;
    unsigned char* customAtlas = stbi_load("atlas.png", &imgW, &imgH, &imgChannels, 4);
    if (customAtlas) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imgW, imgH, 0, GL_RGBA, GL_UNSIGNED_BYTE, customAtlas);
        stbi_image_free(customAtlas);
        printf("Loaded custom texture atlas: atlas.png (%dx%d)\n", imgW, imgH);
    } else {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, atlasData);
        printf("atlas.png not found - using built-in procedural textures.\n");
    }
    free(atlasData);

 unsigned int uiVS = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(uiVS, 1, &uiVertexShaderSource, NULL);
    glCompileShader(uiVS);

    unsigned int uiFS = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(uiFS, 1, &uiFragmentShaderSource, NULL);
    glCompileShader(uiFS);

    unsigned int uiShader = glCreateProgram();
    glAttachShader(uiShader, uiVS);
    glAttachShader(uiShader, uiFS);
    glLinkProgram(uiShader);
    glDeleteShader(uiVS);
    glDeleteShader(uiFS);

    unsigned int crossVAO, crossVBO;
    glGenVertexArrays(1, &crossVAO);
    glGenBuffers(1, &crossVBO);
    glBindVertexArray(crossVAO);
    glBindBuffer(GL_ARRAY_BUFFER, crossVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(crosshairVertices), crosshairVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

         resetWorld();

 glDisable(GL_DEPTH_TEST);
        glUseProgram(uiShader);
        glBindVertexArray(crossVAO);
        glLineWidth(2.0f);
        glDrawArrays(GL_LINES, 0, 4);
        glEnable(GL_DEPTH_TEST);

      while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, 1);
          }

        nk_glfw3_new_frame(&glfw);

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        } else {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }

        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (gameState == 4 && edPlaying) {
            if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && swordSwingTimer <= 0.0f) {
                swordSwingTimer = 0.35f;
                playRetroSound(1);
            }
            if (swordSwingTimer > 0.0f) swordSwingTimer -= deltaTime;

            // Attach selected object (your Sword) to your right hand and swing on Left-Click!
            vec3 rightVec; glm_vec3_cross(camFront, camUp, rightVec); glm_vec3_normalize(rightVec);
            vec3 swordTip = {camPos[0], camPos[1], camPos[2]};
            if (edSelected >= 0 && edObjs[edSelected].active) {
                float swingPhase = (swordSwingTimer > 0.0f) ? sinf((0.35f - swordSwingTimer) / 0.35f * 3.14159f) : 0.0f;
                edObjs[edSelected].pos[0] = camPos[0] + camFront[0] * (1.3f + swingPhase * 0.7f) + rightVec[0] * (0.55f - swingPhase * 0.65f);
                edObjs[edSelected].pos[1] = camPos[1] + camFront[1] * 1.3f - 0.35f - swingPhase * 0.25f;
                edObjs[edSelected].pos[2] = camPos[2] + camFront[2] * (1.3f + swingPhase * 0.7f) + rightVec[2] * (0.55f - swingPhase * 0.65f);
                edObjs[edSelected].rot[0] = -25.0f - swingPhase * 75.0f;
                edObjs[edSelected].rot[1] = -yaw - 90.0f;
                glm_vec3_copy(edObjs[edSelected].pos, swordTip);
            }

            // Enemies (any object taller than 1.5 or sphere above floor) march toward you & get knocked back when hit!
            for (int i = 0; i < MAX_ED_OBJS; i++) {
                if (!edObjs[i].active || i == edSelected) continue;
                if (edObjs[i].scale[0] > 6.0f) continue; // Skip arena floor

                // Apply knockback velocity & gravity
                if (glm_vec3_norm(edVel[i]) > 0.05f) {
                    edObjs[i].pos[0] += edVel[i][0] * deltaTime;
                    edObjs[i].pos[1] += edVel[i][1] * deltaTime;
                    edObjs[i].pos[2] += edVel[i][2] * deltaTime;
                    edVel[i][1] -= 18.0f * deltaTime;
                    edObjs[i].rot[0] += 240.0f * deltaTime;
                    if (edObjs[i].pos[1] < 11.4f) {
                        edObjs[i].pos[1] = 11.4f;
                        glm_vec3_scale(edVel[i], 0.45f, edVel[i]);
                        if (glm_vec3_norm(edVel[i]) < 0.4f) { glm_vec3_zero(edVel[i]); glm_vec3_zero(edObjs[i].rot); }
                    }
                } else if (edObjs[i].scale[1] >= 1.5f) {
                    // March toward player!
                    float dx = camPos[0] - edObjs[i].pos[0];
                    float dz = camPos[2] - edObjs[i].pos[2];
                    float dist = hypotf(dx, dz);
                    if (dist > 1.8f && dist < 40.0f) {
                        edObjs[i].pos[0] += (dx / dist) * 2.4f * deltaTime;
                        edObjs[i].pos[2] += (dz / dist) * 2.4f * deltaTime;
                    }
                }

                // Check Sword hit during active swing!
                if (swordSwingTimer > 0.08f && glm_vec3_distance(swordTip, edObjs[i].pos) < 2.1f) {
                    vec3 kb = {camFront[0] * 14.0f, 7.5f, camFront[2] * 14.0f};
                    glm_vec3_copy(kb, edVel[i]);
                    playRetroSound(2);
                }
            }
        }

        static int walkLatch = 0;
        if ((gameState == 3 || gameState == 4) && !showCodeEditor) {
            if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) {
                if (!walkLatch) { walkMode = !walkMode; playerVelY = 0.0f; walkLatch = 1; }
            } else walkLatch = 0;
        }
        int activeWalk = (walkMode || (gameState == 4 && edPlaying));

        if ((gameState == 3 || gameState == 4) && !showCodeEditor) {
        float speed = 4.5f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS) speed *= 3.0f;
        vec3 right, move;

        vec3 wish = {0.0f, 0.0f, 0.0f};
        vec3 fwdFlat = {camFront[0], activeWalk ? 0.0f : camFront[1], camFront[2]};
        if (glm_vec3_norm(fwdFlat) > 0.001f) glm_vec3_normalize(fwdFlat);
        glm_vec3_crossn(fwdFlat, camUp, right);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) glm_vec3_add(wish, fwdFlat, wish);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) glm_vec3_sub(wish, fwdFlat, wish);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) glm_vec3_add(wish, right, wish);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) glm_vec3_sub(wish, right, wish);
        if (glm_vec3_norm(wish) > 0.001f) {
            glm_vec3_normalize(wish);
            glm_vec3_scale(wish, speed, move);
            if (!activeWalk || gameState != 3) {
                glm_vec3_add(camPos, move, camPos);
            } else {
                int fy = (int)roundf(camPos[1] - 1.3f), ey = (int)roundf(camPos[1] - 0.2f);
                float nx = camPos[0] + move[0], nz = camPos[2] + move[2];
                int ix = (int)roundf(nx), cz = (int)roundf(camPos[2]);
                if (!inBounds(ix, fy, cz) || ((world[ix][fy][cz] == 0 || world[ix][fy][cz] == 10 || world[ix][fy][cz] == 12) && (!inBounds(ix, ey, cz) || world[ix][ey][cz] == 0 || world[ix][ey][cz] == 10 || world[ix][ey][cz] == 12))) camPos[0] = nx;
                int cx = (int)roundf(camPos[0]), iz = (int)roundf(nz);
                if (!inBounds(cx, fy, iz) || ((world[cx][fy][iz] == 0 || world[cx][fy][iz] == 10 || world[cx][fy][iz] == 12) && (!inBounds(cx, ey, iz) || world[cx][ey][iz] == 0 || world[cx][ey][iz] == 10 || world[cx][ey][iz] == 12))) camPos[2] = nz;
            }
        }
        if (!activeWalk) {
            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) camPos[1] += speed;
            if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) camPos[1] -= speed;
        } else {
            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && playerGrounded) {
                playerVelY = 8.8f;
                playerGrounded = 0;
                playRetroSound(0);
            }
            playerVelY -= 22.0f * deltaTime;
            camPos[1] += playerVelY * deltaTime;
            playerGrounded = 0;
            if (gameState == 3) {
                int gx = (int)roundf(camPos[0]), gz = (int)roundf(camPos[2]);
                int startY = (int)floorf(camPos[1] - 0.8f); if (startY >= WORLD_Y) startY = WORLD_Y - 1;
                for (int y = startY; y >= 0; y--) {
                    if (inBounds(gx, y, gz) && world[gx][y][gz] != 0 && world[gx][y][gz] != 10) {
                        float floorY = (float)y + 2.25f;
                        if (camPos[1] <= floorY && playerVelY <= 0.0f) {
                            camPos[1] = floorY;
                            playerVelY = 0.0f;
                            playerGrounded = 1;
                        }
                        break;
                    }
                }
            }
            if (gameState == 4) {
                for (int i = 0; i < MAX_ED_OBJS; i++) {
                    if (!edObjs[i].active || i == edSelected) continue;
                    float hx = edObjs[i].scale[0] * 0.55f, hz = edObjs[i].scale[2] * 0.55f;
                    float topY = edObjs[i].pos[1] + edObjs[i].scale[1] * 0.5f + 1.75f;
                    if (fabsf(camPos[0] - edObjs[i].pos[0]) <= hx && fabsf(camPos[2] - edObjs[i].pos[2]) <= hz) {
                        if (camPos[1] <= topY && camPos[1] >= topY - 1.4f && playerVelY <= 0.0f) {
                            camPos[1] = topY;
                            playerVelY = 0.0f;
                            playerGrounded = 1;
                        }
                    }
                }
                if (camPos[1] < -20.0f) { camPos[0] = 128.0f; camPos[1] = 14.0f; camPos[2] = 132.0f; playerVelY = 0.0f; }
            }
        }

        static int eWasPressed = 0;
        int ePressed = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
        if (ePressed && !eWasPressed) {
            if (hotbar[activeSlot] > 100) equipOrUseSlot(activeSlot);
            else modifyBlock(1);
        }
        eWasPressed = ePressed;

        static int rWasPressed = 0;
        int rPressed = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
        if (rPressed && !rWasPressed) {
            modifyBlock(0);
        }
        rWasPressed = rPressed;

 static int gWasPressed = 0;
        int gPressed = glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS;
        if (gPressed && !gWasPressed) {
            spawnPhysicsBox(selectedBlock, 6.0f);
        }
        gWasPressed = gPressed;

        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
            for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0;
            grabbedBox = -1;
        }

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && !nk_window_is_any_hovered(ctx)) {
            if (grabbedBox == -1) {
                tryGrabPhysicsBox();
            }
        } else {
            grabbedBox = -1;
        }

     if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
         for (int i = 0; i < MAX_PHYS_BOXES; i++) {
             if (physBoxes[i].active && physBoxes[i].toyType == 1) detonateTNT(i);
         }
      }
     static int ballLatch = 0;
     if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) {
         if (!ballLatch) { spawnPhysicsToy(3, 7, 9.0f); ballLatch = 1; }
     } else ballLatch = 0;

        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) selectedBlock = 4;
        if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) selectedBlock = 5;
        if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) selectedBlock = 6;
        if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS) selectedBlock = 7;
        if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS) selectedBlock = 8;
        if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS) selectedBlock = 9;
        if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS) selectedBlock = 10;
        static int invLatch = 0;
        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS && !showCodeEditor) {
            if (!invLatch) { showInventory = !showInventory; invLatch = 1; }
        } else invLatch = 0;
        if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS && !showCodeEditor) gameState = 0;

        static int fWasPressed = 0;
        int fPressed = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;
        if (fPressed && !fWasPressed) {
            for (float d = 0.5f; d <= 6.0f; d += 0.1f) {
                int bx = (int)roundf(camPos[0] + camFront[0] * d);
                int by = (int)roundf(camPos[1] + camFront[1] * d);
                int bz = (int)roundf(camPos[2] + camFront[2] * d);
                if (inBounds(bx, by, bz) && world[bx][by][bz] != 0) {
                    if (world[bx][by][bz] == 4) {
                        switchOn[bx][by][bz] = !switchOn[bx][by][bz]; worldMeshDirty = 1; } else if (world[bx][by][bz] == 9) {
                        world[bx][by][bz] = 0; worldMeshDirty = 1;
                        for (int k = 0; k < MAX_PHYS_BOXES; k++) {
                            if (!physBoxes[k].active) {
                                physBoxes[k].active = 1; physBoxes[k].blockType = 3; physBoxes[k].toyType = 1;
                                physBoxes[k].pos[0] = (float)bx; physBoxes[k].pos[1] = (float)by; physBoxes[k].pos[2] = (float)bz;
                                glm_vec3_zero(physBoxes[k].vel); detonateTNT(k); break;
                            }
                        }
                    }
                    break;
                }
            }
        }
        fWasPressed = fPressed;
     }

        updatePhysics(deltaTime);
        static unsigned char prevPow[WORLD_X][WORLD_Y][WORLD_Z]; updateCircuits(); if (memcmp(prevPow, powered, sizeof(powered)) != 0) { memcpy(prevPow, powered, sizeof(powered)); worldMeshDirty = 1; }
 
        glClearColor(0.78f, 0.54f, 0.44f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        mat4 view, proj;
        vec3 target;
        glm_vec3_add(camPos, camFront, target);
        glm_lookat(camPos, target, camUp, view);
        glm_perspective(glm_rad(45.0f), 1920.0f / 1080.0f, 0.1f, 480.0f, proj);

        glUseProgram(shaderProgram);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBindVertexArray(VAO);

int mvpLoc = glGetUniformLocation(shaderProgram, "mvp");
        int shadowLoc = glGetUniformLocation(shaderProgram, "inShadow");
        int rtLoc = glGetUniformLocation(shaderProgram, "rtLevel");
           int tintLoc = glGetUniformLocation(shaderProgram, "tintColor");

        glUniform3f(tintLoc, 1.0f, 1.0f, 1.0f);

        if (worldMeshDirty) rebuildWorldMesh();
        {
            mat4 model, mvp;
            glm_mat4_identity(model);
            glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
            glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
            glUniform1i(rtLoc, softwareRT);
        glUniform1i(shadowLoc, 0);
            glUniform3f(tintLoc, 1.0f, 1.0f, 1.0f);
            for (int cx = 0; cx < CHUNKS_X; cx++) {
                for (int cz = 0; cz < CHUNKS_Z; cz++) {
                    if (chunkDirty[cx][cz]) rebuildSingleChunk(cx, cz);
                    if (chunkVertCount[cx][cz] > 0) {
                        glBindVertexArray(chunkVAO[cx][cz]);
                        glDrawArrays(GL_TRIANGLES, 0, chunkVertCount[cx][cz]);
                    }
                }
            }
            glBindVertexArray(VAO);
        }
         for (int i = 0; i < MAX_PHYS_BOXES; i++) {
         if (physBoxes[i].active) {
             mat4 model, mvp;
             glm_mat4_identity(model);
             glm_translate(model, physBoxes[i].pos);
             glm_scale(model, (vec3){0.5f, 0.5f, 0.5f});

             if (physBoxes[i].toyType == 1)      glUniform3f(tintLoc, 1.5f, 0.2f, 0.2f);
                else if (physBoxes[i].toyType == 2) glUniform3f(tintLoc, 0.2f, 1.4f, 1.5f);
                else if (physBoxes[i].toyType == 3) glUniform3f(tintLoc, 1.2f, 0.3f, 1.5f);
                else                                glUniform3f(tintLoc, 1.0f, 1.0f, 1.0f);

               if (physBoxes[i].toyType == 4) {
                float expand = (0.4f - physBoxes[i].life) * 11.0f;
                glm_scale(model, (vec3){expand, expand, expand});
                glUniform3f(tintLoc, 2.0f, 0.9f, 0.1f);
            } else if (physBoxes[i].toyType == 5) {
                glm_scale(model, (vec3){0.18f, 0.18f, 0.18f});
                glUniform3f(tintLoc, 2.0f, 0.5f, 0.05f);
            } else if (physBoxes[i].toyType == 6) {
                float faceYaw = (fabsf(physBoxes[i].vel[0]) + fabsf(physBoxes[i].vel[2]) > 0.05f)
                                ? atan2f(physBoxes[i].vel[0], physBoxes[i].vel[2]) : (float)i;
                float flap = (fabsf(physBoxes[i].vel[1]) > 0.35f) ? fabsf(sinf((float)glfwGetTime() * 24.0f)) * 0.65f : 0.05f;
                int sh = isInShadow((int)roundf(physBoxes[i].pos[0]), (int)roundf(physBoxes[i].pos[1]), (int)roundf(physBoxes[i].pos[2]));
                glUniform1i(shadowLoc, sh);

                // 1. Body
                mat4 part; glm_mat4_identity(part);
                glm_translate(part, physBoxes[i].pos);
                glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                glm_scale(part, (vec3){0.42f, 0.34f, 0.52f});
                glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                glUniform3f(tintLoc, 1.85f, 1.82f, 1.75f);
                glDrawArrays(GL_TRIANGLES, 72, 36);

                // 2. Head
                glm_mat4_identity(part);
                glm_translate(part, physBoxes[i].pos);
                glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                glm_translate(part, (vec3){0.0f, 0.24f, 0.22f});
                glm_scale(part, (vec3){0.25f, 0.26f, 0.25f});
                glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                glUniform3f(tintLoc, 1.95f, 1.92f, 1.85f);
                glDrawArrays(GL_TRIANGLES, 72, 36);

                // 3. Red Comb
                glm_mat4_identity(part);
                glm_translate(part, physBoxes[i].pos);
                glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                glm_translate(part, (vec3){0.0f, 0.40f, 0.22f});
                glm_scale(part, (vec3){0.08f, 0.10f, 0.18f});
                glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                glUniform3f(tintLoc, 1.9f, 0.2f, 0.2f);
                glDrawArrays(GL_TRIANGLES, 72, 36);

                // 4. Orange Beak
                glm_mat4_identity(part);
                glm_translate(part, physBoxes[i].pos);
                glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                glm_translate(part, (vec3){0.0f, 0.22f, 0.39f});
                glm_scale(part, (vec3){0.14f, 0.08f, 0.14f});
                glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                glUniform3f(tintLoc, 2.0f, 1.15f, 0.15f);
                glDrawArrays(GL_TRIANGLES, 72, 36);

                // 4b. Big Expressive Eyes (White sclera + Dark pupils)
                for (int side = -1; side != 3; side += 2) {
                    glm_mat4_identity(part);
                    glm_translate(part, physBoxes[i].pos);
                    glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                    glm_translate(part, (vec3){side * 0.105f, 0.27f, 0.29f});
                    glm_scale(part, (vec3){0.09f, 0.11f, 0.09f});
                    glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                    glUniform3f(tintLoc, 2.2f, 2.2f, 2.2f);
                    glDrawArrays(GL_TRIANGLES, 72, 36);

                    glm_mat4_identity(part);
                    glm_translate(part, physBoxes[i].pos);
                    glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                    glm_translate(part, (vec3){side * 0.115f, 0.27f, 0.315f});
                    glm_scale(part, (vec3){0.055f, 0.065f, 0.055f});
                    glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                    glUniform3f(tintLoc, 0.05f, 0.05f, 0.08f);
                    glDrawArrays(GL_TRIANGLES, 72, 36);
                }

                // 4c. Animated Orange Walking Legs
                float walkSwing = (fabsf(physBoxes[i].vel[0]) + fabsf(physBoxes[i].vel[2]) != 0.0f)
                                  ? sinf((float)glfwGetTime() * 18.0f) * 0.55f : 0.0f;
                for (int side = -1; side != 3; side += 2) {
                    glm_mat4_identity(part);
                    glm_translate(part, physBoxes[i].pos);
                    glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                    glm_translate(part, (vec3){side * 0.11f, -0.20f, 0.02f});
                    glm_rotate(part, side * walkSwing, (vec3){1, 0, 0});
                    glm_scale(part, (vec3){0.06f, 0.18f, 0.06f});
                    glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                    glUniform3f(tintLoc, 2.0f, 1.15f, 0.15f);
                    glDrawArrays(GL_TRIANGLES, 72, 36);
                }

                // 5. Left & Right Flapping Wings
                for (int side = -1; side <= 1; side += 2) {
                    glm_mat4_identity(part);
                    glm_translate(part, physBoxes[i].pos);
                    glm_rotate(part, faceYaw, (vec3){0, 1, 0});
                    glm_translate(part, (vec3){side * 0.24f, 0.04f, 0.0f});
                    glm_rotate(part, side * flap, (vec3){0, 0, 1});
                    glm_scale(part, (vec3){0.08f, 0.22f, 0.36f});
                    glm_mat4_mulN((mat4 *[]){&proj, &view, &part}, 3, mvp);
                    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                    glUniform3f(tintLoc, 1.65f, 1.60f, 1.55f);
                    glDrawArrays(GL_TRIANGLES, 72, 36);
                }
                continue;
            } else if (physBoxes[i].toyType == 7) {
                float spd = hypotf(physBoxes[i].vel[0], physBoxes[i].vel[2]);
                float rollYaw = (spd > 0.05f) ? atan2f(physBoxes[i].vel[0], physBoxes[i].vel[2]) : 0.0f;
                float spinAngle = (float)glfwGetTime() * spd * 3.0f;
                mat4 bpart; glm_mat4_identity(bpart);
                glm_translate(bpart, physBoxes[i].pos);
                glm_rotate(bpart, rollYaw, (vec3){0, 1, 0});
                glm_rotate(bpart, spinAngle, (vec3){1, 0, 0});
                glm_mat4_mulN((mat4 *[]){&proj, &view, &bpart}, 3, mvp);
                glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                glUniform3f(tintLoc, 0.02f, 0.20f, 0.50f);
                glDrawArrays(GL_TRIANGLES, sphereStartVert, sphereVertCount);
                continue;
            } else {
                glm_scale(model, (vec3){0.5f, 0.5f, 0.5f});
                if (physBoxes[i].toyType == 1)      glUniform3f(tintLoc, 1.5f, 0.2f, 0.2f);
                else if (physBoxes[i].toyType == 2) glUniform3f(tintLoc, 0.2f, 1.4f, 1.5f);
                else if (physBoxes[i].toyType == 3) glUniform3f(tintLoc, 1.2f, 0.3f, 1.5f);
                else if (physBoxes[i].blockType == 4) glUniform3f(tintLoc, 0.2f, 1.8f, 0.3f);
                else if (physBoxes[i].blockType == 5) glUniform3f(tintLoc, 2.0f, 0.25f, 0.1f);
                else if (physBoxes[i].blockType == 6) glUniform3f(tintLoc, 2.0f, 1.8f, 0.3f);
                else if (physBoxes[i].blockType == 7) glUniform3f(tintLoc, 0.2f, 1.6f, 2.0f);
                else if (physBoxes[i].blockType == 8) glUniform3f(tintLoc, 0.85f, 0.55f, 0.28f);
                else if (physBoxes[i].blockType == 9) glUniform3f(tintLoc, 1.8f, 0.25f, 0.2f);
                else if (physBoxes[i].blockType == 11) glUniform3f(tintLoc, 0.45f, 1.15f, 0.40f);
                else                                glUniform3f(tintLoc, 1.0f, 1.0f, 1.0f);
            }

             glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
             glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
             glUniform1i(shadowLoc, isInShadow((int)roundf(physBoxes[i].pos[0]), (int)roundf(physBoxes[i].pos[1]), (int)roundf(physBoxes[i].pos[2])));
             int bt = physBoxes[i].blockType; int uvOff = (bt == 1) ? 0 : ((bt == 2 || bt == 8) ? 36 : 72); glDrawArrays(GL_TRIANGLES, uvOff, 36);
         }
     }

        if (gameState == 3) {
            for (float d = 0.5f; d <= 6.0f; d += 0.1f) {
                int bx = (int)roundf(camPos[0] + camFront[0] * d);
                int by = (int)roundf(camPos[1] + camFront[1] * d);
                int bz = (int)roundf(camPos[2] + camFront[2] * d);
                if (inBounds(bx, by, bz) && world[bx][by][bz] != 0) {
                    mat4 model, mvp;
                    glm_mat4_identity(model);
                    glm_translate(model, (vec3){(float)bx, (float)by, (float)bz});
                    glm_scale(model, (vec3){1.015f, 1.015f, 1.015f});
                    glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
                    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                    glUniform1i(shadowLoc, 0);
                    glUniform3f(tintLoc, 2.2f, 2.1f, 1.4f);
                    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                    glLineWidth(2.0f);
                    glDrawArrays(GL_TRIANGLES, 72, 36);
                    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                    break;
                }
            }
        }
        static int pickLatch = 0;
        if (gameState == 4 && !edPlaying && !showCodeEditor && !showImportMenu) {
            double mx, my; glfwGetCursorPos(window, &mx, &my);
            int overUI = (mx < 265.0 || mx > 1570.0 || my < 55.0);
            if (!overUI && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
                if (!pickLatch) {
                    pickLatch = 1;
                    float ndcX = (2.0f * (float)mx) / 1920.0f - 1.0f, ndcY = 1.0f - (2.0f * (float)my) / 1080.0f;
                    mat4 invPV, pv; glm_mat4_mul(proj, view, pv); glm_mat4_inv(pv, invPV);
                    vec4 nearP = {ndcX, ndcY, -1.0f, 1.0f}, farP = {ndcX, ndcY, 1.0f, 1.0f};
                    glm_mat4_mulv(invPV, nearP, nearP); glm_vec4_scale(nearP, 1.0f / nearP[3], nearP);
                    glm_mat4_mulv(invPV, farP, farP);   glm_vec4_scale(farP, 1.0f / farP[3], farP);
                    vec3 rayDir = {farP[0]-nearP[0], farP[1]-nearP[1], farP[2]-nearP[2]}; glm_vec3_normalize(rayDir);
                    float bestT = 1000.0f;
                    for (int i = 0; i < MAX_ED_OBJS; i++) {
                        if (!edObjs[i].active) continue;
                        vec3 bmin = {edObjs[i].pos[0]-fabsf(edObjs[i].scale[0])*0.5f, edObjs[i].pos[1]-fabsf(edObjs[i].scale[1])*0.5f, edObjs[i].pos[2]-fabsf(edObjs[i].scale[2])*0.5f};
                        vec3 bmax = {edObjs[i].pos[0]+fabsf(edObjs[i].scale[0])*0.5f, edObjs[i].pos[1]+fabsf(edObjs[i].scale[1])*0.5f, edObjs[i].pos[2]+fabsf(edObjs[i].scale[2])*0.5f};
                        float tmin = 0.0f, tmax = 1000.0f;
                        for (int a = 0; a < 3; a++) {
                            float inv = 1.0f / (fabsf(rayDir[a]) < 1e-5f ? 1e-5f : rayDir[a]);
                            float t0 = (bmin[a] - nearP[a]) * inv, t1 = (bmax[a] - nearP[a]) * inv;
                            if (t0 > t1) { float tmp = t0; t0 = t1; t1 = tmp; }
                            if (t0 > tmin) tmin = t0;
                            if (t1 < tmax) tmax = t1;
                        }
                        if (tmax >= tmin && tmin < bestT) { bestT = tmin; edSelected = i; }
                    }
                }
            } else pickLatch = 0;
        }

        if (gameState == 4 && softwareRT == 2) {
            float rPos[32*4]={0}, rHalf[32*4]={0}, rCol[32*4]={0};
            int rCnt = 0;
            for (int k = 0; k < MAX_ED_OBJS && rCnt < 32; k++) {
                if (!edObjs[k].active) continue;
                rPos[rCnt*4+0]=edObjs[k].pos[0]; rPos[rCnt*4+1]=edObjs[k].pos[1]; rPos[rCnt*4+2]=edObjs[k].pos[2];
                rPos[rCnt*4+3]=(edObjs[k].shape == 1) ? 1.0f : 0.0f;
                rHalf[rCnt*4+0]=fabsf(edObjs[k].scale[0])*0.5f; rHalf[rCnt*4+1]=fabsf(edObjs[k].scale[1])*0.5f; rHalf[rCnt*4+2]=fabsf(edObjs[k].scale[2])*0.5f;
                rCol[rCnt*4+0]=edObjs[k].color[0]*0.65f; rCol[rCnt*4+1]=edObjs[k].color[1]*0.65f; rCol[rCnt*4+2]=edObjs[k].color[2]*0.65f;
                rCol[rCnt*4+3]=(edObjs[k].shape == 1 || edObjs[k].scale[0] > 6.0f) ? 0.38f : 0.15f;
                rCnt++;
            }
            mat4 pv, invPV; glm_mat4_mul(proj, view, pv); glm_mat4_inv(pv, invPV);
            glDisable(GL_DEPTH_TEST);
            glUseProgram(realRTProg);
            glUniform3fv(glGetUniformLocation(realRTProg, "camPos"), 1, camPos);
            glUniformMatrix4fv(glGetUniformLocation(realRTProg, "invPV"), 1, GL_FALSE, (float*)invPV);
            glUniform1i(glGetUniformLocation(realRTProg, "edBoxCount"), rCnt);
            glUniform4fv(glGetUniformLocation(realRTProg, "edBoxPos"), rCnt, rPos);
            glUniform4fv(glGetUniformLocation(realRTProg, "edBoxHalf"), rCnt, rHalf);
            glUniform4fv(glGetUniformLocation(realRTProg, "edBoxCol"), rCnt, rCol);
            glBindVertexArray(rtQuadVAO);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            glEnable(GL_DEPTH_TEST);
        } else if (gameState == 4) {
            glBindVertexArray(VAO);
            glUniform1i(shadowLoc, 0);
            for (int i = 0; i < MAX_ED_OBJS; i++) {
                if (!edObjs[i].active) continue;
                mat4 em, mvp; glm_mat4_identity(em);
                glm_translate(em, edObjs[i].pos);
                glm_rotate(em, glm_rad(edObjs[i].rot[0]), (vec3){1,0,0});
                glm_rotate(em, glm_rad(edObjs[i].rot[1]), (vec3){0,1,0});
                glm_rotate(em, glm_rad(edObjs[i].rot[2]), (vec3){0,0,1});
                glm_scale(em, edObjs[i].scale);
                glm_mat4_mulN((mat4 *[]){&proj, &view, &em}, 3, mvp);
                glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                float hi = (i == edSelected) ? 1.35f : 1.0f;
                glUniform3f(tintLoc, edObjs[i].color[0]*hi, edObjs[i].color[1]*hi, edObjs[i].color[2]*hi);
                if (edObjs[i].shape == 0) glDrawArrays(GL_TRIANGLES, 72, 36);
                else if (edObjs[i].shape == 1) glDrawArrays(GL_TRIANGLES, sphereStartVert, sphereVertCount);
                else if (edObjs[i].shape == 2 && customObjVAO != 0) {
                    glBindVertexArray(customObjVAO);
                    glDrawArrays(GL_TRIANGLES, 0, customObjVertCount);
                    glBindVertexArray(VAO);
                }
            }
        }
        glDisable(GL_DEPTH_TEST);
        glUseProgram(uiShader);
        glBindVertexArray(crossVAO);
        glDrawArrays(GL_TRIANGLES, 0, 12);
        glEnable(GL_DEPTH_TEST);

         if (gameState == 0) {
            if (nk_begin(ctx, "LIMITED ENGINE - Beta 0.3", nk_rect(660, 200, 600, 560), NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 45, 1); nk_label(ctx, "LIMITED ENGINE (Beta 0.3 - 256x96x256)", NK_TEXT_CENTERED);
                nk_layout_row_dynamic(ctx, 60, 1);
                if (nk_button_label(ctx, "Play / Create New World")) gameState = 1;
                if (nk_button_label(ctx, "Make Your Own Game Editor")) {
                    memset(world, 0, sizeof(world));
                    memset(switchOn, 0, sizeof(switchOn));
                    for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0;
                    camPos[0] = 128.0f; camPos[1] = 13.0f; camPos[2] = 136.0f;
                    yaw = -90.0f; pitch = -12.0f;
                    worldMeshDirty = 1;
                    showCodeEditor = 0;
                    gameState = 4;
                }
                if (nk_button_label(ctx, "Load Saved World"))        gameState = 2;
                if (nk_button_label(ctx, "Resume Current World"))    gameState = 3;
                if (nk_button_label(ctx, "Settings"))                gameState = 5;
                if (nk_button_label(ctx, "Quit Engine"))             glfwSetWindowShouldClose(window, 1);
            }
            nk_end(ctx);
        } else if (gameState == 1) {
            if (nk_begin(ctx, "Create New World", nk_rect(640, 220, 640, 480), NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 30, 1); nk_label(ctx, "World Name:", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 38, 1); nk_edit_string(ctx, NK_EDIT_SIMPLE, newWorldName, &newWorldNameLen, sizeof(newWorldName)-1, nk_filter_default); newWorldName[newWorldNameLen] = 0;
                nk_layout_row_dynamic(ctx, 30, 1); nk_label(ctx, "World Generator Type:", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 45, 2);
                if (nk_button_label(ctx, newWorldType == 0 ? "[X] 8-Layer Flat" : "8-Layer Flat")) newWorldType = 0;
                if (nk_button_label(ctx, newWorldType == 1 ? "[X] Hills + Trees & Grass" : "Hills + Trees & Grass")) newWorldType = 1;
                nk_layout_row_dynamic(ctx, 30, 1); nk_label(ctx, "World Seed:", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 38, 1); nk_edit_string(ctx, NK_EDIT_SIMPLE, newWorldSeedStr, &newWorldSeedLen, sizeof(newWorldSeedStr)-1, nk_filter_decimal); newWorldSeedStr[newWorldSeedLen] = 0;
                nk_layout_row_dynamic(ctx, 55, 2);
                if (nk_button_label(ctx, "Generate & Play")) { generateWorld(newWorldType, (unsigned int)atoi(newWorldSeedStr)); gameState = 3; }
                if (nk_button_label(ctx, "Back to Menu")) gameState = 0;
            }
            nk_end(ctx);
        } else if (gameState == 2) {
            if (nk_begin(ctx, "Load Saved World", nk_rect(660, 240, 600, 440), NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                for (int slot = 1; slot <= 5; slot++) {
                    char fn[32], lbl[64]; snprintf(fn, sizeof(fn), "save%d.dat", slot); snprintf(lbl, sizeof(lbl), "Load Slot %d (%s)", slot, fn);
                    nk_layout_row_dynamic(ctx, 48, 1);
                    if (nk_button_label(ctx, lbl)) { loadWorld(fn); worldMeshDirty = 1; gameState = 3; }
                }
                nk_layout_row_dynamic(ctx, 48, 1); if (nk_button_label(ctx, "Back to Menu")) gameState = 0;
            }
            nk_end(ctx);
        } else if (gameState == 5) {
            if (nk_begin(ctx, "Engine Settings (Beta 0.4)", nk_rect(640, 220, 640, 440), NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 32, 1);
                nk_label(ctx, "Software Ray-Tracing (Shadows & Global Illumination):", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 48, 3);
                if (nk_button_label(ctx, softwareRT == 0 ? "[X] OFF" : "OFF"))   { softwareRT = 0; worldMeshDirty = 1; }
                if (nk_button_label(ctx, softwareRT == 1 ? "[X] LOW" : "LOW"))   { softwareRT = 1; worldMeshDirty = 1; }
                if (nk_button_label(ctx, softwareRT == 2 ? "[X] HIGH" : "HIGH")) { softwareRT = 2; worldMeshDirty = 1; }

                nk_layout_row_dynamic(ctx, 32, 1);
                nk_label(ctx, "Procedural Sound Effects:", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 48, 2);
                if (nk_button_label(ctx, soundEnabled == 1 ? "[X] Sound: ON" : "Sound: ON"))   soundEnabled = 1;
                if (nk_button_label(ctx, soundEnabled == 0 ? "[X] Sound: OFF" : "Sound: OFF")) soundEnabled = 0;

                nk_layout_row_dynamic(ctx, 52, 1);
                if (nk_button_label(ctx, "Back to Main Menu")) gameState = 0;
            }
            nk_end(ctx);
        } else if (gameState == 4) {
            if (nk_begin(ctx, "EditorTopBar", nk_rect(0, 0, 1920, 50), NK_WINDOW_NO_SCROLLBAR | NK_WINDOW_BORDER)) {
                nk_layout_row_dynamic(ctx, 34, 11);
                if (nk_button_label(ctx, edPlaying ? "[STOP]" : "PLAY")) {
                    edPlaying = !edPlaying;
                    if (edPlaying) {
                        for (int k = 0; k < MAX_ED_OBJS; k++) {
                            glm_vec3_copy(edObjs[k].pos, edSavedPos[k]);
                            glm_vec3_copy(edObjs[k].rot, edSavedRot[k]);
                            glm_vec3_zero(edVel[k]);
                        }
                    } else {
                        for (int k = 0; k < MAX_ED_OBJS; k++) {
                            glm_vec3_copy(edSavedPos[k], edObjs[k].pos);
                            glm_vec3_copy(edSavedRot[k], edObjs[k].rot);
                            glm_vec3_zero(edVel[k]);
                        }
                    }
                }
                if (nk_button_label(ctx, "+ Add Block"))  addEditorObj("Block", 0);
                if (nk_button_label(ctx, "+ Add Ball"))   addEditorObj("Ball", 1);
                if (nk_button_label(ctx, edMode == 0 ? "[Move]" : "Move"))     edMode = 0;
                if (nk_button_label(ctx, edMode == 1 ? "[Rotate]" : "Rotate")) edMode = 1;
                if (nk_button_label(ctx, edMode == 2 ? "[Scale]" : "Scale"))   edMode = 2;
                if (nk_button_label(ctx, "Duplicate") && edSelected >= 0 && edObjs[edSelected].active) {
                    int src = edSelected, dst = addEditorObj("Copy", edObjs[src].shape);
                    if (dst != -1) {
                        glm_vec3_copy(edObjs[src].pos, edObjs[dst].pos); edObjs[dst].pos[0] += 1.2f;
                        glm_vec3_copy(edObjs[src].rot, edObjs[dst].rot);
                        glm_vec3_copy(edObjs[src].scale, edObjs[dst].scale);
                        glm_vec3_copy(edObjs[src].color, edObjs[dst].color);
                    }
                }
                if (nk_button_label(ctx, "Delete") && edSelected >= 0) { edObjs[edSelected].active = 0; edSelected = -1; }
                if (nk_button_label(ctx, showCodeEditor ? "Hide Code" : "</> Code")) showCodeEditor = !showCodeEditor;
                if (nk_button_label(ctx, showImportMenu ? "Close Import" : "Import")) showImportMenu = !showImportMenu;
                if (nk_button_label(ctx, "Main Menu")) { edPlaying = 0; gameState = 0; }
            }
            nk_end(ctx);

            if (nk_begin(ctx, "Objects", nk_rect(10, 60, 250, 950), NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 28, 1);
                for (int i = 0; i < MAX_ED_OBJS; i++) {
                    if (!edObjs[i].active) continue;
                    char lbl[48]; snprintf(lbl, sizeof(lbl), "%s%s", (i == edSelected) ? "> " : "  ", edObjs[i].name);
                    if (nk_button_label(ctx, lbl)) edSelected = i;
                }
            }
            nk_end(ctx);

            if (nk_begin(ctx, "Inspector", nk_rect(1580, 60, 330, 950), NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                if (edSelected >= 0 && edObjs[edSelected].active) {
                    EditorObj* eo = &edObjs[edSelected];
                    nk_layout_row_dynamic(ctx, 26, 1); nk_labelf(ctx, NK_TEXT_LEFT, "Selected: %s", eo->name);
                    float* vec = (edMode == 0) ? eo->pos : ((edMode == 1) ? eo->rot : eo->scale);
                    const char* modeLbl = (edMode == 0) ? "Move (Position)" : ((edMode == 1) ? "Rotate (Degrees)" : "Scale (Size)");
                    float step = (edMode == 1) ? 5.0f : 0.1f, minV = (edMode == 1) ? -360.0f : -250.0f, maxV = (edMode == 1) ? 360.0f : 250.0f;
                    nk_layout_row_dynamic(ctx, 24, 1); nk_label(ctx, modeLbl, NK_TEXT_LEFT);
                    nk_layout_row_dynamic(ctx, 30, 1);
                    vec[0] = nk_propertyf(ctx, "#X:", minV, vec[0], maxV, step, step * 0.5f);
                    vec[1] = nk_propertyf(ctx, "#Y:", minV, vec[1], maxV, step, step * 0.5f);
                    vec[2] = nk_propertyf(ctx, "#Z:", minV, vec[2], maxV, step, step * 0.5f);
                    nk_layout_row_dynamic(ctx, 24, 1); nk_label(ctx, "Color (R / G / B)", NK_TEXT_LEFT);
                    nk_layout_row_dynamic(ctx, 28, 3);
                    eo->color[0] = nk_propertyf(ctx, "#R", 0.0f, eo->color[0], 2.0f, 0.05f, 0.02f);
                    eo->color[1] = nk_propertyf(ctx, "#G", 0.0f, eo->color[1], 2.0f, 0.05f, 0.02f);
                    eo->color[2] = nk_propertyf(ctx, "#B", 0.0f, eo->color[2], 2.0f, 0.05f, 0.02f);
                } else {
                    nk_layout_row_dynamic(ctx, 28, 1); nk_label(ctx, "Click '+ Add Block' at top", NK_TEXT_LEFT);
                }
                nk_layout_row_dynamic(ctx, 32, 1);
                if (nk_button_label(ctx, "Run Inspector Audit")) runEditorAudit();
                nk_layout_row_dynamic(ctx, 220, 1);
                int aLen = (int)strlen(edAudit);
                nk_edit_string(ctx, NK_EDIT_BOX | NK_EDIT_MULTILINE | NK_EDIT_READ_ONLY, edAudit, &aLen, sizeof(edAudit) - 1, nk_filter_default);
            }
            nk_end(ctx);
        } else {
        if (nk_begin(ctx, "Hotbar10", nk_rect(180, 970, 1560, 62), NK_WINDOW_BORDER | NK_WINDOW_NO_SCROLLBAR)) {
            nk_layout_row_dynamic(ctx, 42, 13);
            for (int sl = 0; sl < 10; sl++) {
                char slLbl[32];
                snprintf(slLbl, sizeof(slLbl), "%s%d:%s", (sl == activeSlot) ? "[" : "", (sl + 1) % 10, getItemLabel(hotbar[sl]));
                if (nk_button_label(ctx, slLbl)) equipOrUseSlot(sl);
            }
            if (nk_button_label(ctx, showInventory ? "Close Inv" : "Inv (I)")) showInventory = !showInventory;
            if (nk_button_label(ctx, showCodeEditor ? "Close Code" : "</> Code")) showCodeEditor = !showCodeEditor;
            if (nk_button_label(ctx, "Menu")) gameState = 0;
        }
        nk_end(ctx);

        if (showInventory) {
            if (nk_begin(ctx, "Inventory (Blocks, Balls & Physics Boxes)", nk_rect(460, 220, 1000, 560), NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 28, 1);
                nk_labelf(ctx, NK_TEXT_LEFT, "Active Hotbar Slot [%d]: %s — Click any item below to equip:", (activeSlot + 1) % 10, getItemLabel(hotbar[activeSlot]));
                nk_layout_row_dynamic(ctx, 26, 1); nk_label(ctx, "Blocks (1 - 13):", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 44, 5);
                int allBlocks[13] = {1, 2, 3, 13, 12, 4, 5, 6, 7, 8, 9, 10, 11};
                for (int b = 0; b < 13; b++) {
                    if (nk_button_label(ctx, getItemLabel(allBlocks[b]))) { hotbar[activeSlot] = allBlocks[b]; selectedBlock = allBlocks[b]; }
                }
                nk_layout_row_dynamic(ctx, 26, 1); nk_label(ctx, "Balls, Physics Boxes & Creatures:", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 44, 6);
                int allToys[6] = {101, 102, 103, 104, 105, 106};
                for (int t = 0; t < 6; t++) {
                    if (nk_button_label(ctx, getItemLabel(allToys[t]))) { hotbar[activeSlot] = allToys[t]; equipOrUseSlot(activeSlot); }
                }
                nk_layout_row_dynamic(ctx, 26, 1); nk_label(ctx, "World & Physics Controls:", NK_TEXT_LEFT);
                nk_layout_row_dynamic(ctx, 42, 5);
                if (nk_button_label(ctx, "+100 Mix")) { for (int i = 0; i < 100; i++) spawnPhysicsToy(((i % 10) + 1), (i % 7 == 0) ? 2 : 0, 4.0f + (i % 16) * 0.8f); }
                if (nk_button_label(ctx, worldGravity == 0.0f ? "Gravity: OFF" : "Gravity: ON")) { worldGravity = (worldGravity == 0.0f) ? -18.0f : 0.0f; for (int k = 0; k < MAX_PHYS_BOXES; k++) { physBoxes[k].sleeping = 0; physBoxes[k].sleepTimer = 0.0f; } }
                if (nk_button_label(ctx, "Clear Boxes")) { for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0; grabbedBox = -1; }
                if (nk_button_label(ctx, showSaveMenu ? "Close Saves" : "Saves / Loads")) showSaveMenu = !showSaveMenu;
                if (nk_button_label(ctx, "Reset World")) resetWorld();
            }
            nk_end(ctx);
        }

  if (showSaveMenu) {
         if (nk_begin(ctx, "World Saves & Loads", nk_rect(40, 40, 420, 320),
                      NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE)) {
             for (int slot = 1; slot <= 5; slot++) {
                 char filename[32];
                 char label[64];
                 snprintf(filename, sizeof(filename), "save%d.dat", slot);

                 int exists = saveExists(filename);
                 snprintf(label, sizeof(label), "Slot %d (%s)", slot, exists ? "Saved" : "Empty");

                 nk_layout_row_dynamic(ctx, 38, 4);
                 nk_label(ctx, label, NK_TEXT_LEFT);

                 if (nk_button_label(ctx, "Save")) {
                     saveWorld(filename);
                 }
                 if (nk_button_label(ctx, "Load")) {
                     if (exists) loadWorld(filename); worldMeshDirty = 1;
                 }
                 if (nk_button_label(ctx, "Delete")) {
                     if (exists && remove(filename) == 0) {
                         printf("Deleted %s\n", filename);
                     }
                 }
             }

             nk_layout_row_dynamic(ctx, 35, 1);
             if (nk_button_label(ctx, "Close")) {
                 showSaveMenu = 0;
             }
         }
         nk_end(ctx);
     }


        }
        if (gameState == 4 && showImportMenu) {
            if (nk_begin(ctx, "Import / Export Game (.lua)", nk_rect(600, 200, 720, 480), NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 38, 2);
                if (nk_button_label(ctx, "Import Blender .obj (256-Tri)...")) {
                    browseAndImportOBJ();
                    showImportMenu = 0;
                }
                if (nk_button_label(ctx, "Browse .lua Script...")) {
                    browseAndImportLua();
                    showImportMenu = 0;
                }

                nk_layout_row_dynamic(ctx, 26, 1);
                nk_label(ctx, "Or Import Built-In Starter Game Template (No File Needed!):", NK_TEXT_LEFT);

                nk_layout_row_dynamic(ctx, 36, 3);
                if (nk_button_label(ctx, "Half Sword Arena")) {
                    const char* tpl = "add_obj(0); move_obj(128,10,128); scale_obj(16,0.4,16); color_obj(0.32,0.34,0.38)\n"
                                      "add_obj(0); move_obj(124,11.4,124); scale_obj(0.9,2.2,0.7); color_obj(1.4,0.25,0.25)\n"
                                      "add_obj(1); move_obj(124,12.9,124); scale_obj(0.8,0.8,0.8); color_obj(1.1,1.1,1.2)\n"
                                      "add_obj(0); move_obj(132,11.4,124); scale_obj(0.9,2.2,0.7); color_obj(0.45,0.20,0.65)\n"
                                      "add_obj(1); move_obj(132,12.9,124); scale_obj(0.8,0.8,0.8); color_obj(0.9,0.9,1.0)\n"
                                      "add_obj(0); move_obj(128.6,11.6,132.5); rot_obj(-25,0,-15); scale_obj(0.12,2.4,0.25); color_obj(1.7,1.75,1.9)\n";
                    strncpy(codeBuffer, tpl, sizeof(codeBuffer)-1); codeLen = (int)strlen(codeBuffer);
                    runSandboxCode(codeBuffer); showImportMenu = 0;
                }
                if (nk_button_label(ctx, "Parkour Obby")) {
                    const char* tpl = "for i=1,8 do add_obj(0); move_obj(128, 10+i*0.8, 130-i*2.5); scale_obj(2.2,0.4,1.6); color_obj(0.2, 0.75+i*0.1, 1.3) end\n";
                    strncpy(codeBuffer, tpl, sizeof(codeBuffer)-1); codeLen = (int)strlen(codeBuffer);
                    runSandboxCode(codeBuffer); showImportMenu = 0;
                }
                if (nk_button_label(ctx, "Bowling Pins")) {
                    const char* tpl = "add_obj(0); move_obj(128,10,124); scale_obj(4,0.3,18); color_obj(0.75,0.52,0.28)\n"
                                      "for r=1,3 do for c=1,r do add_obj(0); move_obj(126.5+(c-r*0.5)*1.1, 11.1, 118-r*1.1); scale_obj(0.45,1.6,0.45); color_obj(1.6,1.6,1.6) end end\n"
                                      "add_obj(1); move_obj(128,10.7,131); scale_obj(0.9,0.9,0.9); color_obj(0.05,0.35,1.6)\n";
                    strncpy(codeBuffer, tpl, sizeof(codeBuffer)-1); codeLen = (int)strlen(codeBuffer);
                    runSandboxCode(codeBuffer); showImportMenu = 0;
                }

                nk_layout_row_dynamic(ctx, 26, 1);
                nk_label(ctx, "Export Current Editor Scene to .lua File:", NK_TEXT_LEFT);

                nk_layout_row_dynamic(ctx, 36, 2);
                nk_edit_string(ctx, NK_EDIT_SIMPLE, importFileName, &importNameLen, sizeof(importFileName) - 1, nk_filter_default);
                importFileName[importNameLen] = '\0';
                if (nk_button_label(ctx, "Export / Save .lua")) {
                    exportLuaFile(importFileName);
                    showImportMenu = 0;
                }

                nk_layout_row_dynamic(ctx, 34, 1);
                if (nk_button_label(ctx, "Close")) showImportMenu = 0;
            }
            nk_end(ctx);
        }

        if (showCodeEditor && (gameState == 3 || gameState == 4)) {
            struct nk_rect ceRect = (gameState == 4) ? nk_rect(0, 50, 1920, 1030) : nk_rect(1480, 40, 420, 520);
            if (nk_begin(ctx, "Lua 5.4 Code Editor", ceRect, NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 25, 1);
                nk_label(ctx, (gameState == 4) ? "Fullscreen Lua 5.4 Editor (add_obj, move_obj, rot_obj, scale_obj, color_obj):" : "Type Sandbox Commands:", NK_TEXT_LEFT);

                nk_layout_row_dynamic(ctx, (gameState == 4) ? 840 : 320, 1);
                nk_edit_string(ctx, NK_EDIT_BOX | NK_EDIT_MULTILINE, codeBuffer, &codeLen, sizeof(codeBuffer) - 1, nk_filter_default);
                codeBuffer[codeLen] = '\0';

                nk_layout_row_dynamic(ctx, 40, 4);
                if (nk_button_label(ctx, "RUN CODE")) {
                    codeBuffer[codeLen] = '\0';
                    runSandboxCode(codeBuffer);
                }
                if (nk_button_label(ctx, "Paste")) {
                    const char* clip = glfwGetClipboardString(window);
                    if (clip) {
                        strncpy(codeBuffer, clip, sizeof(codeBuffer) - 1);
                        codeBuffer[sizeof(codeBuffer) - 1] = '\0';
                        codeLen = (int)strlen(codeBuffer);
                        snprintf(codeStatus, sizeof(codeStatus), "Pasted %d chars!", codeLen);
                    }
                }
                if (nk_button_label(ctx, "Copy")) {
                    codeBuffer[codeLen] = '\0';
                    glfwSetClipboardString(window, codeBuffer);
                    snprintf(codeStatus, sizeof(codeStatus), "Copied script!");
                }
                if (nk_button_label(ctx, "Clear Text")) {
                    codeLen = 0;
                    codeBuffer[0] = '\0';
                    snprintf(codeStatus, sizeof(codeStatus), "Editor cleared.");
                }

                nk_layout_row_dynamic(ctx, 30, 1);
                nk_label(ctx, codeStatus, NK_TEXT_LEFT);
            }
            nk_end(ctx);
        }

        nk_glfw3_render(&glfw, NK_ANTI_ALIASING_ON, 512 * 1024, 128 * 1024);
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

