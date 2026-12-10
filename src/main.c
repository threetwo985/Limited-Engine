#include <cglm/cglm.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>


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

const char* vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 apos;\n"
    "layout (location = 1) in vec2 aTex;\n"
    "out vec2 TexCoord;\n"
    "out vec3 FragPos;\n"
    "uniform mat4 mvp;\n"
    "void main() {\n"
    "   gl_Position = mvp * vec4(apos, 1.0);\n"
    "   TexCoord = aTex;\n"
    "   FragPos = apos;\n"
    "}\0";

const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec2 TexCoord;\n"
    "in vec3 FragPos;\n"
    "uniform sampler2D ourTexture;\n"
    "uniform int inShadow;\n"
    "void main() {\n"
    "   vec2 pixelCoord = clamp(TexCoord * 512.0, floor(TexCoord * 32.0 - 0.001) * 16.0 + 0.1, (floor(TexCoord * 32.0 - 0.001) + 1.0) * 16.0 - 0.1);\n"
    "   vec4 texColor = texture(ourTexture, pixelCoord / 512.0);\n"
    "\n"
    "   vec3 normal = normalize(cross(dFdx(FragPos), dFdy(FragPos)));\n"
    "   vec3 sunDir = normalize(vec3(0.45, 0.85, 0.35));\n"
    "   float sunLight = max(dot(normal, sunDir), 0.0);\n"
    "\n"
    "   // If a roof/wall blocks the sun, drop direct sunlight to 0!\n"
    "   if (inShadow == 1) {\n"
    "       sunLight = 0.0;\n"
    "   }\n"
    "\n"
    "   float brightness = 0.45 + 0.55 * sunLight;\n"
    "   FragColor = vec4(texColor.rgb * brightness, texColor.a);\n"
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

#define GRID_SIZE 16
int world[GRID_SIZE][GRID_SIZE][GRID_SIZE] = {0};

int inBounds(int x, int y, int z) {
    return x >= 0 && x < GRID_SIZE &&
           y >= 0 && y < GRID_SIZE &&
           z >= 0 && z < GRID_SIZE;
}

int isInShadow(int x, int y, int z) {
    for (int step = 1; step < GRID_SIZE; step++) {
        int checkX = x + (step / 2);
        int checkY = y + step;
        int checkZ = z;

        if (!inBounds(checkX, checkY, checkZ)) break;
        if (world[checkX][checkY][checkZ] != 0) {
            return 1;
        }
    }
    return 0;
}

int selectedBlock = 1;

void modifyBlock(int action) {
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
                world[bx][by][bz] = 0;
            } else if (action == 1 && inBounds(prevX, prevY, prevZ)) {
                world[prevX][prevY][prevZ] = selectedBlock;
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
        if (selectedBlock < 1) selectedBlock = 3;
    } else if (yoffset < 0) {
        selectedBlock++;
        if (selectedBlock > 3) selectedBlock = 1;
    }

    if (selectedBlock == 1) printf("Selected: [1] Grass Block\n");
    if (selectedBlock == 2) printf("Selected: [2] Dirt Block\n");
    if (selectedBlock == 3) printf("Selected: [3] Stone Block\n");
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

#define MAX_PHYS_BOXES 100

typedef struct {
    vec3 pos;
    vec3 vel;
    int active;
    int blockType;
} PhysicsBox;

PhysicsBox physBoxes[MAX_PHYS_BOXES] = {0};
float worldGravity = -18.0f;
int grabbedBox = -1;

void spawnPhysicsBox(int type, float throwSpeed) {
    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (!physBoxes[i].active) {
            physBoxes[i].active = 1;
            physBoxes[i].blockType = type;

            vec3 offset;
            glm_vec3_scale(camFront, 1.5f, offset);
            glm_vec3_add(camPos, offset, physBoxes[i].pos);

            glm_vec3_scale(camFront, throwSpeed, physBoxes[i].vel);
            physBoxes[i].vel[1] += 2.5f;
            return;
        }
    }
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

        if (i == grabbedBox) {
            vec3 holdOffset, targetPos, pullDir;
            glm_vec3_scale(camFront, 2.5f, holdOffset);
            glm_vec3_add(camPos, holdOffset, targetPos);

            glm_vec3_sub(targetPos, physBoxes[i].pos, pullDir);
            glm_vec3_scale(pullDir, 15.0f, physBoxes[i].vel);
        } else {
            physBoxes[i].vel[1] += worldGravity * dt;
        }

        physBoxes[i].pos[0] += physBoxes[i].vel[0] * dt;
        int gx = (int)roundf(physBoxes[i].pos[0]);
        int gy = (int)roundf(physBoxes[i].pos[1]);
        int gz = (int)roundf(physBoxes[i].pos[2]);
        if (inBounds(gx, gy, gz) && world[gx][gy][gz] != 0) {
            physBoxes[i].pos[0] -= physBoxes[i].vel[0] * dt;
            physBoxes[i].vel[0] *= (i == grabbedBox) ? 0.0f : -0.5f;
        }

        physBoxes[i].pos[1] += physBoxes[i].vel[1] * dt;
        gx = (int)roundf(physBoxes[i].pos[0]);
        gy = (int)roundf(physBoxes[i].pos[1] - 0.25f);
        gz = (int)roundf(physBoxes[i].pos[2]);
        if (inBounds(gx, gy, gz) && world[gx][gy][gz] != 0) {
            if (physBoxes[i].vel[1] <= 0.0f) {
                physBoxes[i].pos[1] = (float)gy + 0.75f;
            } else {
                physBoxes[i].pos[1] -= physBoxes[i].vel[1] * dt;
            }

            if (i == grabbedBox) {
                physBoxes[i].vel[1] = 0.0f;
            } else {
                physBoxes[i].vel[1] *= -0.45f;
                physBoxes[i].vel[0] *= 0.85f;
                physBoxes[i].vel[2] *= 0.85f;
                if (fabsf(physBoxes[i].vel[1]) < 0.8f) physBoxes[i].vel[1] = 0.0f;
            }
        }

        physBoxes[i].pos[2] += physBoxes[i].vel[2] * dt;
        gx = (int)roundf(physBoxes[i].pos[0]);
        gy = (int)roundf(physBoxes[i].pos[1]);
        gz = (int)roundf(physBoxes[i].pos[2]);
        if (inBounds(gx, gy, gz) && world[gx][gy][gz] != 0) {
            physBoxes[i].pos[2] -= physBoxes[i].vel[2] * dt;
            physBoxes[i].vel[2] *= (i == grabbedBox) ? 0.0f : -0.5f;
        }

        if (physBoxes[i].pos[1] < -10.0f) {
            physBoxes[i].active = 0;
        }
    }

    for (int i = 0; i < MAX_PHYS_BOXES; i++) {
        if (!physBoxes[i].active) continue;
        for (int j = i + 1; j < MAX_PHYS_BOXES; j++) {
            if (!physBoxes[j].active) continue;

            float dx = physBoxes[j].pos[0] - physBoxes[i].pos[0];
            float dy = physBoxes[j].pos[1] - physBoxes[i].pos[1];
            float dz = physBoxes[j].pos[2] - physBoxes[i].pos[2];

            float overlapX = 0.5f - fabsf(dx);
            float overlapY = 0.5f - fabsf(dy);
            float overlapZ = 0.5f - fabsf(dz);

            if (overlapX > 0.0f && overlapY > 0.0f && overlapZ > 0.0f) {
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
}

int showCodeEditor = 0;
char codeBuffer[1024] = "gravity -18\nspawn 5\n";
int codeLen = 20;
char codeStatus[128] = "Ready! Try: gravity -2, spawn 10, explode, clear";

void runSandboxCode(const char* script) {
    char copy[1024];
    strncpy(copy, script, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';

    char* line = strtok(copy, "\n;");
    int commandsRun = 0;

    while (line != NULL) {
        while (*line == ' ' || *line == '\t') line++;

        float val = 0.0f;
        int count = 0;

        if (sscanf(line, "gravity %f", &val) == 1 || sscanf(line, "gravity = %f", &val) == 1) {
            worldGravity = val;
            snprintf(codeStatus, sizeof(codeStatus), "Gravity set to %.1f", worldGravity);
            commandsRun++;
        } else if (sscanf(line, "spawn %d", &count) == 1) {
            if (count > 50) count = 50;
            for (int i = 0; i < count; i++) {
                spawnPhysicsBox((i % 3) + 1, 4.0f + (i % 5));
            }
            snprintf(codeStatus, sizeof(codeStatus), "Spawned %d physics cubes!", count);
            commandsRun++;
        } else if (strncmp(line, "explode", 7) == 0) {
            for (int i = 0; i < MAX_PHYS_BOXES; i++) {
                if (physBoxes[i].active) {
                    physBoxes[i].vel[0] += ((rand() % 20) - 10);
                    physBoxes[i].vel[1] += 12.0f + (rand() % 8);
                    physBoxes[i].vel[2] += ((rand() % 20) - 10);
                }
            }
            snprintf(codeStatus, sizeof(codeStatus), "BOOM! Exploded all cubes!");
            commandsRun++;
        } else if (strncmp(line, "clear", 5) == 0) {
            for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0;
            grabbedBox = -1;
            snprintf(codeStatus, sizeof(codeStatus), "Cleared all physics cubes.");
            commandsRun++;
        }
        line = strtok(NULL, "\n;");
    }

    if (commandsRun == 0) {
        snprintf(codeStatus, sizeof(codeStatus), "Unknown command! Try: gravity, spawn, explode, clear");
    }
}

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
        size_t read = fread(world, sizeof(world), 1, f);
        fclose(f);
        if (read == 1) printf("World loaded from %s!\n", filename);
    }
}

int showSaveMenu = 0;

int saveExists(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (f) {
        fclose(f);
        return 1;
    }
    return 0;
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

    GLFWwindow* window = glfwCreateWindow(1920, 1080, "My C OpenGL Engine", NULL, NULL);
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
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);

glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
glEnableVertexAttribArray(1);

    unsigned char* atlasData = calloc(512 * 512 * 4, 1);
    setTileColor(atlasData, 0, 0,  60, 180,  75);
    setTileColor(atlasData, 1, 0, 130,  90,  50);
    setTileColor(atlasData, 2, 0, 135, 135, 140);

   
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, atlasData);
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

    for (int x = 0; x < GRID_SIZE; x++) {
        for (int z = 0; z < GRID_SIZE; z++) {
            world[x][0][z] = 1;
        }
    }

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

        float speed = 4.5f * deltaTime;
        vec3 right, move;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            glm_vec3_scale(camFront, speed, move);
            glm_vec3_add(camPos, move, camPos);
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            glm_vec3_scale(camFront, speed, move);
            glm_vec3_sub(camPos, move, camPos);
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            glm_vec3_crossn(camFront, camUp, right);
            glm_vec3_scale(right, speed, move);
            glm_vec3_sub(camPos, move, camPos);
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            glm_vec3_crossn(camFront, camUp, right);
            glm_vec3_scale(right, speed, move);
            glm_vec3_add(camPos, move, camPos);
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            camPos[1] += speed;
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
            camPos[1] -= speed;

        static int eWasPressed = 0;
        int ePressed = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
        if (ePressed && !eWasPressed) {
            modifyBlock(1);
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

        updatePhysics(deltaTime);

        rWasPressed = rPressed;

        glClearColor(0.35f, 0.52f, 0.72f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        mat4 view, proj;
        vec3 target;
        glm_vec3_add(camPos, camFront, target);
        glm_lookat(camPos, target, camUp, view);
        glm_perspective(glm_rad(45.0f), 1920.0f / 1080.0f, 0.1f, 100.0f, proj);

        glUseProgram(shaderProgram);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBindVertexArray(VAO);

int mvpLoc = glGetUniformLocation(shaderProgram, "mvp");
        int shadowLoc = glGetUniformLocation(shaderProgram, "inShadow");

        for (int x = 0; x < GRID_SIZE; x++) {
            for (int y = 0; y < GRID_SIZE; y++) {
                for (int z = 0; z < GRID_SIZE; z++) {
                    int type = world[x][y][z];
                    if (type != 0) {
                        mat4 model, mvp;
                        glm_mat4_identity(model);
                        glm_translate(model, (vec3){(float)x, (float)y, (float)z});

                        glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
                        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
                        glUniform1i(shadowLoc, isInShadow(x, y, z));
                        glDrawArrays(GL_TRIANGLES, (type - 1) * 36, 36);
                    }
                }
            }
        }
         for (int i = 0; i < MAX_PHYS_BOXES; i++) {
         if (physBoxes[i].active) {
             mat4 model, mvp;
             glm_mat4_identity(model);
             glm_translate(model, physBoxes[i].pos);
             glm_scale(model, (vec3){0.5f, 0.5f, 0.5f});

             glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
             glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, (float*)mvp);
             glUniform1i(shadowLoc, isInShadow((int)roundf(physBoxes[i].pos[0]), (int)roundf(physBoxes[i].pos[1]), (int)roundf(physBoxes[i].pos[2])));
             glDrawArrays(GL_TRIANGLES, (physBoxes[i].blockType - 1) * 36, 36);
         }
     }


        glDisable(GL_DEPTH_TEST);
        glUseProgram(uiShader);
        glBindVertexArray(crossVAO);
        glDrawArrays(GL_TRIANGLES, 0, 12);
        glEnable(GL_DEPTH_TEST);

          if (nk_begin(ctx, "Sandbox Bar", nk_rect(350, 920, 1220, 65), NK_WINDOW_BORDER | NK_WINDOW_NO_SCROLLBAR)) {
            nk_layout_row_dynamic(ctx, 40, 8);
            if (nk_button_label(ctx, "+ Grass Cube")) spawnPhysicsBox(1, 5.0f);
            if (nk_button_label(ctx, "+ Dirt Cube"))  spawnPhysicsBox(2, 5.0f);
            if (nk_button_label(ctx, "+ Stone Cube")) spawnPhysicsBox(3, 5.0f);
            if (nk_button_label(ctx, "Cube Rain (10)")) {
                for (int i = 0; i < 10; i++) spawnPhysicsBox((i % 3) + 1, 3.0f + i);
            }
            if (nk_button_label(ctx, worldGravity == 0.0f ? "Gravity: OFF" : "Gravity: ON")) {
                worldGravity = (worldGravity == 0.0f) ? -18.0f : 0.0f;
            }
            if (nk_button_label(ctx, "Clear All")) {
                for (int i = 0; i < MAX_PHYS_BOXES; i++) physBoxes[i].active = 0;
                grabbedBox = -1;
            }
            if (nk_button_label(ctx, showSaveMenu ? "Close Loads" : "Loads")) {
                showSaveMenu = !showSaveMenu;
            }
            if (nk_button_label(ctx, showCodeEditor ? "Close Code" : "</> Code")) {
                showCodeEditor = !showCodeEditor;
            }
        }
        nk_end(ctx);

        if (showCodeEditor) {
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
                     if (exists) loadWorld(filename);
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


            if (nk_begin(ctx, "Sandbox Code Editor", nk_rect(1480, 40, 420, 520),
                         NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE)) {
                nk_layout_row_dynamic(ctx, 25, 1);
                nk_label(ctx, "Type Sandbox Commands:", NK_TEXT_LEFT);

                nk_layout_row_dynamic(ctx, 320, 1);
                nk_edit_string(ctx, NK_EDIT_BOX, codeBuffer, &codeLen, sizeof(codeBuffer) - 1, nk_filter_default);
                codeBuffer[codeLen] = '\0';

                nk_layout_row_dynamic(ctx, 40, 2);
                if (nk_button_label(ctx, "RUN CODE")) {
                    runSandboxCode(codeBuffer);
                }
                if (nk_button_label(ctx, "Clear Text")) {
                    codeLen = 0;
                    codeBuffer[0] = '\0';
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

