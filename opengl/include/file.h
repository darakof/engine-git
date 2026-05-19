#ifndef FILE_HEADER
#define FILE_HEADER

#ifdef __unix
#include <sys/stat.h>
#include <unistd.h>
#endif

#include "stb_image.h"

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

typedef struct {
  size_t size;
  char* data;
} File;

typedef struct {
  unsigned int width;
  unsigned int height;
  unsigned char *data;
  unsigned int format;
} Image;

File *File_Create(const char* fileName);
void File_Free(File *file);

Image *Image_Create(const char* fileName);
void Image_Free(Image *image);

#endif // FILE_HEADER
