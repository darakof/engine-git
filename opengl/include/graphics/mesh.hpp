#pragma once

#include "glad/glad.h"
#include "GL/gl.h"

class Mesh {
public:
  Mesh(const float *data, const unsigned int datalen, const unsigned short indices, const unsigned int indicesLen);
private:
  unsigned int VAO;
  unsigned int VBO;
  unsigned int EBO;
}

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

