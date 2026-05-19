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
  unsigned short index_count;
  unsigned short max_index;
  unsigned short max_vert;
} TextMesh;

typedef struct {
  Renderer_Handle Mesh;
  unsigned short index_count;
  Renderer_Handle Shader;
  Renderer_Handle Texture;
  int texLoc;
  mat4 mvp;
  int mvpLoc;

  // font specific data for now
  Renderer_Handle EBO;
  Renderer_Handle VBO;

} RendererCMD;

TextMesh *Renderer_CreateTextMesh(unsigned short max_chars);
void Renderer_UpdateTextMesh(TextMesh *textMesh, const float *vertex_data, unsigned int vertex_size, int vert_offset, const unsigned short *index_data, unsigned int index_size, int index_offset);
TextMesh *Renderer_GenerateTextVertices(TextMesh* textMesh, Font* font, const char* text, float start_x, float start_y);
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
