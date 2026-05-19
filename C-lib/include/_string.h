#ifndef STRING_H
#define STRING_H

#include <stddef.h>

typedef struct string_t {
  size_t length;
  size_t capacity;
  char *data;
} string_t;

string_t *string_create(size_t init_capacity);
string_t *string_from_char(const char *data, size_t length);
void string_push_back(string_t *string, const char c);
char string_get(string_t *string, size_t index);
void string_shrink(string_t *string);
void string_destroy(string_t *string);

#endif //  STRING_H
