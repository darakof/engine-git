#ifndef PROGRAM_HEADER
#define PROGRAM_HEADER

#include "glad/glad.h"

typedef unsigned int ProgramID;
ProgramID currentPID;

static inline void useProgram(ProgramID ID) {
  glad_glUseProgram(ID);
  currentPID = ID;
}

static inline void ProgramSetBool(const char *name, GLint value) {
  glad_glUniform1i(glad_glGetUniformLocation(currentPID, name), value);
}
static inline void ProgramSetInt(const char *name, GLint value) {
  glad_glUniform1i(glad_glGetUniformLocation(currentPID, name), value);
}
static inline void ProgramSetFloat(const char *name, GLfloat value) {
  glad_glUniform1f(glad_glGetUniformLocation(currentPID, name), value);
}

#endif // PROGRAM_HEADER
