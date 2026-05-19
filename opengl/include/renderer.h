#ifndef RENDERER_H
#define RENDERER_H

#include "cglm/cglm.h"
#include "glad/glad.h"
#include <GL/gl.h>
#include <GLFW/glfw3.h>

#include "font.h"

typedef GLuint Renderer_Handle;

typedef struct {
  Renderer_Handle VAO;
  Renderer_Handle VBO;
  Renderer_Handle EBO;
  unsigned int index_count;
  unsigned int max_index;
  unsigned int max_vert;
} TextMesh;

typedef struct {
  Renderer_Handle Mesh;
  unsigned short index_count;
  Renderer_Handle Shader;
  Renderer_Handle* Texture;
  int *texLoc;
  int texCount;
  mat4 mvp;
  int mvpLoc;
} RendererCMD;

TextMesh *Renderer_CreateTextMesh(unsigned short max_chars);
void Renderer_DrawText(FontAtlas* font, TextMesh* text_mesh, Renderer_Handle shader, const char* text, vec2 position, vec3 color, mat4 projection);
Renderer_Handle Renderer_CreateMesh(const float* data, const unsigned int dataLen, const unsigned short* indices, const unsigned int indicesLen);
Renderer_Handle Renderer_CreateProgram(const char* vertex, const int vertexLen, const char* fragment, const int fragmentLen);
Renderer_Handle Renderer_CreateTexture(const unsigned char* data, unsigned int width, unsigned int height, unsigned int format);
void Renderer_SetScissoring(int x, int y, int width, int height);
void Renderer_EndScissoring(void);
void Renderer_BeginDraw(void);
void Renderer_Start2DPass(void);
void Renderer_Start3DPass(void);
void Renderer_Draw(RendererCMD cmd);
void Renderer_EndDraw(GLFWwindow* window);
#endif // RENDERER_H
