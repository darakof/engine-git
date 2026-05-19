#include "cglm/mat4.h"
#include "cglm/util.h"
#include "glad/glad.h"
#include <GL/gl.h>
#include <GL/glext.h>
#include <GLFW/glfw3.h>

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "cglm/cglm.h"

#include "file.h"
#include "font.h"
#include "shader.h"
#include "program.h"
#include "renderer.h"

#define SPADE_OFFSET 3
#define HEARTS_OFFSET 2
#define DIAMONDS_OFFSET 1
#define CLUBS_OFFSET 0

int aspectRation = 16/9;
uint32_t WIDTH = 1920;
uint32_t HEIGHT = 1080;
mat4 projection2D, projection3D;

GLFWwindow *createWindow(int glMajor, int glMinor, const char *title, GLFWmonitor *monitor, GLFWwindow *share) {
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, glMajor);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, glMinor);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, title, monitor, share);
  if (window == NULL){
    perror("Failed to create window!");
    glfwTerminate();
    exit(1);
  }

  return window;
}

void glfw_error_callback(int error, const char *desc) {
  printf("ERROR::GLFW (code: %d) %s", error, desc);
}
void framebuffer_resize_callback(GLFWwindow *window, int width, int height) {
  width = height * aspectRation;
  glfwSetWindowSize(window, width, height);
  glViewport(0, 0, width, height);
  glm_perspective(glm_rad(45.0f), (float)WIDTH/(float)HEIGHT, 0.1f, 100.0f, projection3D);
  glm_ortho(0.0f, (float)WIDTH, (float)HEIGHT, 0.0f, -1.0f, 1.0f, projection2D);
  WIDTH = width;
  HEIGHT = height;
}

void initGlad(void) {
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    perror("failed to initialize GLAD");
    glfwTerminate();
    exit(-1);
  }
}

void processInput(GLFWwindow *window) {
  glfwPollEvents();
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
    glfwSetWindowShouldClose(window, GLFW_TRUE);
  }
}


int main(void) {
  glfwInit();
  glfwSetErrorCallback(glfw_error_callback);
  GLFWwindow *window = createWindow(4, 6, "OpenGL", NULL, NULL);
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_resize_callback);

  initGlad();

  glad_glEnable(GL_DEPTH_TEST);

  glViewport(0, 0, WIDTH, HEIGHT);
  glClearColor(0.67f, 0.41f, 0.21f, 1.0f);

  float vert[20] = {
    -0.5f, -0.7f, 0.0f, 0.0f, 0.0f,
    -0.5f,  0.7f, 0.0f, 0.0f, 1.0f,
     0.5f,  0.7f, 0.0f, 1.0f, 1.0f,
     0.5f, -0.7f, 0.0f, 1.0f, 0.0f
  };

  unsigned short indices[6] = {
    0, 1, 2,
    0, 2, 3
  };

  char *cardImages[52] = {
    "/home/main/engine/opengl/assets/textures/cards/2_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/2_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/2_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/2_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/3_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/3_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/3_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/3_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/4_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/4_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/4_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/4_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/5_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/5_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/5_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/5_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/6_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/6_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/6_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/6_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/7_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/7_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/7_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/7_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/8_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/8_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/8_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/8_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/9_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/9_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/9_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/9_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/10_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/10_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/10_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/10_of_spades.png",
    "/home/main/engine/opengl/assets/textures/cards/ace_of_clubs.png",
    "/home/main/engine/opengl/assets/textures/cards/ace_of_diamonds.png",
    "/home/main/engine/opengl/assets/textures/cards/ace_of_hearts.png",
    "/home/main/engine/opengl/assets/textures/cards/ace_of_spades2.png",
    "/home/main/engine/opengl/assets/textures/cards/jack_of_clubs2.png",
    "/home/main/engine/opengl/assets/textures/cards/jack_of_diamonds2.png",
    "/home/main/engine/opengl/assets/textures/cards/jack_of_hearts2.png",
    "/home/main/engine/opengl/assets/textures/cards/jack_of_spades2.png",
    "/home/main/engine/opengl/assets/textures/cards/king_of_clubs2.png",
    "/home/main/engine/opengl/assets/textures/cards/king_of_diamonds2.png",
    "/home/main/engine/opengl/assets/textures/cards/king_of_hearts2.png",
    "/home/main/engine/opengl/assets/textures/cards/king_of_spades2.png",
    "/home/main/engine/opengl/assets/textures/cards/queen_of_clubs2.png",
    "/home/main/engine/opengl/assets/textures/cards/queen_of_diamonds2.png",
    "/home/main/engine/opengl/assets/textures/cards/queen_of_hearts2.png",
    "/home/main/engine/opengl/assets/textures/cards/queen_of_spades2.png",
  };
  uint8_t texLen = 52;
  Renderer_Handle *Textures = malloc(52*sizeof(Renderer_Handle));

  for (int i = 0; i < texLen; i++) {
    Image *textureFile = Image_Create(cardImages[i]);
    Textures[i] = Renderer_CreateTexture(textureFile->data, textureFile->width, textureFile->height, textureFile->format);
    Image_Free(textureFile);
  }

  File *vertexFile, *fragmentFile, *fontVert, *fontFrag;
  vertexFile = File_Create("assets/shaders/basic.vert");
  fragmentFile = File_Create("assets/shaders/basic.frag");
  fontVert = File_Create("assets/shaders/text.vert");
  fontFrag = File_Create("assets/shaders/text.frag");
  
  Renderer_Handle shaderProgram = Renderer_CreateProgram(vertexFile->data, vertexFile->size, fragmentFile->data, fragmentFile->size);
  Renderer_Handle fontProgram = Renderer_CreateProgram(fontVert->data, fontVert->size, fontFrag->data, fontFrag->size);
  
  Renderer_Handle VAO = Renderer_CreateMesh(vert, 20, indices, 6);
  FontAtlas *Font = Font_Load("assets/font/Roboto.ttf", 32.0f);
  TextMesh *text = Renderer_CreateTextMesh(1);

  glad_glClearColor(0.2f, 0.2f, 0.3f, 1.0f);
  unsigned int mvpLoc = glad_glGetUniformLocation(shaderProgram, "mvp");
  unsigned int texLoc = glad_glGetUniformLocation(shaderProgram, "uTexture_0");
  unsigned int tex2Loc = glad_glGetUniformLocation(shaderProgram, "uTexture_1");

  glm_mat4_identity(projection2D);
  glm_mat4_identity(projection3D);
  glm_perspective(glm_rad(45.0f), (float)WIDTH/(float)HEIGHT, 0.1f, 100.0f, projection3D);
  glm_ortho(0.0f, (float)WIDTH, (float)HEIGHT, 0.0f, -1.0f, 1.0f, projection2D);

  RendererCMD cmd;
  cmd.Texture = malloc(2*sizeof(Renderer_Handle));
  cmd.texLoc = malloc(2*sizeof(Renderer_Handle));

  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    Renderer_BeginDraw();

    mat4 model, view, mvp;
    glm_mat4_identity(model);
    glm_mat4_identity(view);

    glm_rotate(model, (float)glfwGetTime(), (vec3){0.5f,1.0f,0.0f});
    glm_translate(view, (vec3){0.0f,0.0f,-3.0f});

    glm_mat4_mul(projection3D, view, mvp);
    glm_mat4_mul(mvp, model, mvp);

    cmd.Mesh = VAO;
    cmd.index_count = 6;
    cmd.Shader = shaderProgram;
    cmd.Texture[0] = Textures[0+CLUBS_OFFSET];
    cmd.Texture[1] = Textures[12*4+CLUBS_OFFSET];
    cmd.texCount = 2;
    cmd.texLoc[0] = texLoc;
    cmd.texLoc[1] = tex2Loc;
    glm_mat4_copy(mvp, cmd.mvp);
    cmd.mvpLoc = mvpLoc;
    
    Renderer_Start2DPass();
    Renderer_Draw(cmd);

    vec3 white = {1.0f, 1.0f, 1.0f};
    vec2 text_pos = {50.0f, 50.0f};
    Renderer_DrawText(Font, text, fontProgram, "hi chat", text_pos, white, projection2D);
    
    Renderer_EndDraw(window);
  }

  free(Textures);
  Font_Delete(Font);
  glfwTerminate();
  return 0;
}
