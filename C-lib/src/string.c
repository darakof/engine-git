#include "_string.h"
#include "_error.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t set_all_lower_bits_to_one(size_t n) {
  if (n == 0) {
    return 0;
  }

  int leading_zeros;
  if (sizeof(size_t) == sizeof(unsigned long long)) {
    leading_zeros = __builtin_clzll(n);
  } else {
    leading_zeros = __builtin_clzl(n);
  }

  size_t all_ones = (size_t)-1;

  return all_ones >> leading_zeros;
}

string_t *string_create(size_t init_capacity) {
  if (init_capacity < 1)
    init_capacity = 8;
  string_t *string = malloc(sizeof(string_t));
  if (string == NULL) {
    char init_cap_str[32];
    snprintf(init_cap_str, sizeof(init_cap_str), "%zu", init_capacity);
    Create_Error("Memory allocation failed when creating struct", "string_create", init_cap_str);
    return NULL;
  }
  string->data = malloc(init_capacity * sizeof(char));
  if (string->data == NULL) {
    free(string);
    char init_cap_str[32];
    snprintf(init_cap_str, sizeof(init_cap_str), "%zu", init_capacity);
    Create_Error("Memory allocation failed when alocating char array", "string_create", init_cap_str);
    return NULL;
  }

  string->length = 0;
  string->capacity = init_capacity;

  string->data[0] = '\0';
  return string;
}

string_t *string_from_char(const char *data, size_t length) {
  size_t capacity = set_all_lower_bits_to_one(length + 1);
  string_t *string = string_create(capacity);
  if (string == NULL)
    return NULL;

  memcpy(string->data, data, length);
  string->length = length;
  string->data[string->length] = '\0';

  return string;
}

void string_push_back(string_t *string, const char c) {
  if (string->length >= string->capacity - 1) {
    string->capacity *= 2;
    char *new_string_data_ptr = realloc(string->data, string->capacity);
    if (new_string_data_ptr == NULL) {
      perror("Memory allocation failed");
      exit(1);
    }

    string->data = new_string_data_ptr;
  }
  string->data[string->length++] = c;
  string->data[string->length] = '\0';
}

char string_get(string_t *string, size_t index) { return string->data[index]; }

void string_shrink(string_t *string) {
  char *new_data = realloc(string->data, string->length);
  if (new_data == NULL) {
    perror("Memmory allocation failed");
    return;
  }

  string->data = new_data;
  string->capacity = string->length;
}

void string_destroy(string_t *self) {
  free(self->data);
  free(self);
}

int main(void) {
  string_t *string = string_create(6);
  string_push_back(string, 'a');
  printf("the character at string[0] is \'%c\'\n", string_get(string, 0));
  string_destroy(string);

  char *text = "test test, test?";
  size_t textLength = 16;
  string_t *charstring = string_from_char(text, textLength);

  printf("the string is: %s\n", charstring->data);

  char *moreText = " coma should be before this text,";
  size_t moreTextLength = 33;
  string_t *testInsert = string_from_char(moreText, moreTextLength);

  printf("%zu, %zu\n", testInsert->length, testInsert->capacity);
  string_shrink(testInsert);
  printf("%zu, %zu\n", testInsert->length, testInsert->capacity);

  string_destroy(testInsert);
  string_destroy(charstring);
  return 0;
}
