#include "renderer.h"
#include "cglm/types.h"
#include "file.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <stdint.h>
#include <stdlib.h>



Renderer_Handle Renderer_CreateMesh(const float *data, const unsigned int dataLen, const unsigned short *indices, const unsigned int indicesLen) {
  unsigned int VAO;
  glad_glGenVertexArrays(1, &VAO);
  glad_glBindVertexArray(VAO);

  unsigned int VBO;
  glad_glGenBuffers(1, &VBO);

  glad_glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glad_glBufferData(GL_ARRAY_BUFFER, dataLen*sizeof(float), data, GL_STATIC_DRAW);

  glad_glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), 0);
  glad_glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3*sizeof(float)));
  glad_glEnableVertexAttribArray(0);
  glad_glEnableVertexAttribArray(1);

  unsigned int EBO;
  glad_glGenBuffers(1, &EBO);
  glad_glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glad_glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesLen*sizeof(unsigned short), indices, GL_STATIC_DRAW);

  glad_glBindVertexArray(0);

  return VAO;
}
Renderer_Handle Renderer_CreateProgram(const char* vertex, const int vertexLen, const char* fragment, const int fragmentLen) {
  unsigned int shaderVert = glad_glCreateShader(GL_VERTEX_SHADER);
  unsigned int shaderFrag = glad_glCreateShader(GL_FRAGMENT_SHADER);
  glad_glShaderSource(shaderVert, 1, (const char* const*)&vertex, &vertexLen);
  glad_glCompileShader(shaderVert);
  glad_glShaderSource(shaderFrag, 1, (const char* const*)&fragment, &fragmentLen);
  glad_glCompileShader(shaderFrag);

  #ifdef DEBUG
  int success;
  char infoLog[512];
  glad_glGetShaderiv(shaderVert, GL_COMPILE_STATUS, &success);
  if (!success){
    glad_glGetShaderInfoLog(shaderVert, 512, NULL, &infoLog[0]);
    printf("ERROR::OPENGL::SHADER::VERT %s\n", infoLog);
    return 0;
  }
  glad_glGetShaderiv(shaderFrag, GL_COMPILE_STATUS, &success);
  if (!success){
    glad_glGetShaderInfoLog(shaderFrag, 512, NULL, &infoLog[0]);
    printf("ERROR::OPENGL::SHADER::FRAG %s\n", infoLog);
    return 0;
  }
  #endif

  unsigned int program;
  program = glad_glCreateProgram();
  glad_glAttachShader(program, shaderVert);
  glad_glAttachShader(program, shaderFrag);
  glad_glLinkProgram(program);

  #ifdef DEBUG
  glad_glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    glad_glGetProgramInfoLog(program, 512, NULL, &infoLog[0]);
    printf("ERROR::OPENGL::PROGRAM::LINKING %s\n", infoLog);
  }
  #endif

  glad_glDeleteShader(shaderVert);
  glad_glDeleteShader(shaderFrag);

  return program;
}
Renderer_Handle Renderer_CreateTexture(const unsigned char *data, unsigned int width, unsigned int height, unsigned int format) {
  unsigned int texture;
  glad_glGenTextures(1, &texture);
  glad_glBindTexture(GL_TEXTURE_2D, texture);

  glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  float borderColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  glad_glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

  glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glad_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  GLenum internalFormat = 0;
  GLenum dataFormat = 0;
  if (format == 3) {
    internalFormat = GL_RGB8;
    dataFormat = GL_RGB;
  }
  else if (format == 4) {
    internalFormat = GL_RGBA8;
    dataFormat = GL_RGBA;
  }
  else if (format == 1) {
    internalFormat = GL_R8;
    dataFormat = GL_RED;
  }


  glad_glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
  glGenerateMipmap(GL_TEXTURE_2D);

  glad_glBindTexture(GL_TEXTURE_2D, 0);

  return texture;
}
void Renderer_SetScissoring(int x, int y, int width, int height) {
  glad_glEnable(GL_SCISSOR_TEST);
  glad_glScissor(x, y, width, height);
}
void Renderer_EndScissoring(void) {
  glad_glDisable(GL_SCISSOR_TEST);
}

void Renderer_BeginDraw(void) {
  glad_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Renderer_Start2DPass(void) {
  glad_glDisable(GL_DEPTH_TEST);
  glad_glClear(GL_DEPTH_BUFFER_BIT);
  glad_glEnable(GL_BLEND);
  glad_glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

}
void Renderer_Start3DPass(void) {
  glad_glEnable(GL_DEPTH_TEST);
}
void Renderer_Draw(RendererCMD cmd) {
  glad_glUseProgram(cmd.Shader);
  glad_glUniformMatrix4fv(cmd.mvpLoc, 1, GL_FALSE, (const float*)cmd.mvp);
  glad_glUniform1i(cmd.texLoc[0], 0);
  glad_glActiveTexture(GL_TEXTURE0);
  glad_glBindTexture(GL_TEXTURE_2D, cmd.Texture[0]);
  glad_glUniform1i(cmd.texLoc[1], 1);
  glad_glActiveTexture(GL_TEXTURE1);
  glad_glBindTexture(GL_TEXTURE_2D, cmd.Texture[1]);
  glad_glBindVertexArray(cmd.Mesh);
  glad_glDrawElements(GL_TRIANGLES, cmd.index_count, GL_UNSIGNED_SHORT, 0);
}
void Renderer_EndDraw(GLFWwindow* window) {
  glad_glBindVertexArray(0);
  glfwSwapBuffers(window);
}
