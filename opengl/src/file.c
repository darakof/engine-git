#include "file.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

File *File_Create(const char* fileName) {
  FILE *fptr = fopen(fileName, "r");
  unsigned long file_len = -1;
#ifdef __unix
  struct stat file_info;
  int fd = fileno(fptr);
  if (fstat(fd, &file_info) != -1) {
    file_len = file_info.st_size;
  } else {
    perror("ERROR::FILE failed getting length");
  }
#else
  if (fseek(fptr, 0, SEEK_END) == 0) {
    file_len = ftell(fptr);
  } else {
    perror("ERROR::FILE failed getting length");
  }
#endif
  char *buffer = malloc(file_len+1);
  fread(buffer, file_len, 1, fptr);
  buffer[file_len] = '\0';
  File *outputFile = malloc(sizeof(File));
  outputFile->data = buffer;
  outputFile->size = file_len;

  return outputFile;
}
void File_Free(File *file) {
  free(file->data);
  free(file);
}

Image *Image_Create(const char* fileName) {
  int width, height, format;
  unsigned char *data = stbi_load(fileName, &width, &height, &format, 0);
  if (data == NULL) {
    printf("ERROR::IMAGE failed to load texture: %s. Reason %s\n", fileName, stbi_failure_reason());
    return NULL;
  }
  Image *outputImage = malloc(sizeof(Image));
  outputImage->data = data;
  outputImage->height = height;
  outputImage->width = width;
  outputImage->format = format;

  return outputImage;
}
void Image_Free(Image *image) {
  stbi_image_free(image->data);
  free(image);
}

