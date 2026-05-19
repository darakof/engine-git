#include "dstring.h"
#include "_error.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static inline int dstrHdrSize(char type) {
  switch (type&DSTR_TYPE_MASK) {
    case DSTR_TYPE_5:
      return sizeof(struct dstr_5);
    case DSTR_TYPE_8:
      return sizeof(struct dstr_8);
    case DSTR_TYPE_16:
      return sizeof(struct dstr_16);
    case DSTR_TYPE_32:
      return sizeof(struct dstr_32);
    case DSTR_TYPE_64:
      return sizeof(struct dstr_64);
  }
  return 0;
}

static inline char dstrReqType(size_t string_size) {
  if (string_size < 1<<5)
    return DSTR_TYPE_5;
  if (string_size < 1<<8)
    return DSTR_TYPE_8;
  if (string_size < 1<<16)
    return DSTR_TYPE_16;
#if (LONG_MAX == LLONG_MAX)
  if (string_size < 1ll<<32)
    return DSTR_TYPE_32;
  return DSTR_TYPE_64;
#else
  return DSTR_TYPE_32;
#endif
}

str dstrnewlen(const char *init, size_t initlen) {
  void *sh;
  str s;
  char type = dstrReqType(initlen);
  // idk the guy said that you shouldnt use type 5 since its bad at appending and thats the reason for empty strings
  if (type == DSTR_TYPE_5 && initlen == 0) type = DSTR_TYPE_8;
  int hdrlen = dstrHdrSize(type);
  unsigned char *fp; // flag pointer

  sh = malloc(hdrlen+initlen+1);
  if (sh == NULL) return NULL;
  if (!init)
    memset(sh, 0, hdrlen+initlen+1);
  s = (char*)sh+hdrlen;
  fp = ((unsigned char*)s)-1;
  switch (type) {
    case DSTR_TYPE_5:
      *fp = type | (initlen << DSTR_TYPE_BITS);
      break;
    case DSTR_TYPE_8: {
      DSTR_TYPE_VAR(8, s);
      sh->len = initlen;
      sh->alloc = initlen;
      *fp = type;
      break;
    }
    case DSTR_TYPE_16: {
      DSTR_TYPE_VAR(16, s);
      sh->len = initlen;
      sh->alloc = initlen;
      *fp = type;
      break;
    }
    case DSTR_TYPE_32: {
      DSTR_TYPE_VAR(32, s);
      sh->len = initlen;
      sh->alloc = initlen;
      *fp = type;
      break;
    }
    case DSTR_TYPE_64: {
      DSTR_TYPE_VAR(64, s);
      sh->len = initlen;
      sh->alloc = initlen;
      *fp = type;
      break;
    }
  }
  if (initlen && init)
    memcpy(s, init, initlen);
  s[initlen] = '\0';
  return s;
}

str dstrempty(void) {
  return dstrnewlen("", 0);
}

str dstrnew(const char *init) {
  size_t initlen = (init == NULL) ? 0 : strlen(init);
  return dstrnewlen(init, initlen);
}

// duplicate
str dstrdup(const str s) {
  return dstrnewlen(s, dstrlen(s));
}

void dstrfree(str s) {
  if (s == NULL) return;
  free((char*)s-dstrHdrSize(s[-1]));
}

void dstrupdatelen(str s) {
  size_t reallen = strlen(s);
  dstrsetlen(s, reallen);
}

void dstrclear(str s) {
  dstrsetlen(s, 0);
  s[0] = '\0';
}

str dstrMakeRoomFor(str s, size_t addlen) {
  void *sh, *newsh;
  size_t avail = dstravail(s);
  size_t len, newlen, reqlen;
  char type, oldtype = s[-1] & DSTR_TYPE_MASK;
  int hdrlen;

  if (avail >= addlen) return s;

  len = dstrlen(s);
  sh = (char*)s-dstrHdrSize(oldtype);
  reqlen = newlen = (len+addlen);
  if (newlen < DSTR_MAX_PREALLOC)
    newlen *= 2;
  else
    newlen += DSTR_MAX_PREALLOC;

  type = dstrReqType(newlen);

  // type 5 does not have a way to store allocated space so dstrMakeRoomFor() must be called every time you append
  if (type == DSTR_TYPE_5) type = DSTR_TYPE_8;

  hdrlen = dstrHdrSize(type);
  assert(hdrlen + newlen + 1 > reqlen); // if size_t overflows
  if (oldtype==type) {
    newsh = realloc(sh, hdrlen+newlen+1);
    if (newsh == NULL) return NULL;
    s = (char*)newsh+hdrlen;
  } else {
    newsh = malloc(hdrlen+newlen+1);
    if (newsh == NULL) return NULL;
    memcpy((char*)newsh+hdrlen, s, len+1);
    free(sh);
    s = (char*)newsh+hdrlen;
    s[-1] = type;
    dstrsetlen(s, len);
  }
  dstrsetalloc(s, newlen);
  return s;
}

str dstrRemoveFreeSpace(str s){
  void *sh, *newsh;
  char type, oldtype = s[-1] & DSTR_TYPE_MASK;
  int hdrlen, oldhdrlen = dstrHdrSize(oldtype);
  size_t len = dstrlen(s);
  size_t avail = dstravail(s);
  sh = (char*)s-oldhdrlen;

  if (avail == 0) return s;

  type = dstrReqType(len);
  hdrlen = dstrHdrSize(type);

  if (oldtype == type || type > DSTR_TYPE_8) {
    newsh = realloc(sh, oldhdrlen+len+1);
    if (newsh == NULL) return NULL;
    s = (char*)newsh+oldhdrlen;
  } else {
    newsh = malloc(hdrlen+len+1);
    if (newsh == NULL) return NULL;
    memcpy((char*)newsh+hdrlen, s, len+1);
    free(sh);
    s = (char*)newsh+hdrlen;
    s[-1] = type;
    dstrsetlen(s, len);
  }
  dstrsetalloc(s, len);
  return s;
}

size_t dstrAllocSize(str s) {
  size_t alloc = dstralloc(s);
  return dstrHdrSize(s[-1])+alloc+1;
}

void *dstrAllocPtr(str s) {
  return (void*) (s-dstrHdrSize(s[-1]));
}

void dstrIncrLen(str s, ssize_t incr) {
  unsigned char flags = s[-1];
  size_t len;
  switch (flags&DSTR_TYPE_MASK) {
    case DSTR_TYPE_5:
      unsigned char *fp = ((unsigned char*)s)-1;
      unsigned char oldlen = DSTR_TYPE_5_LEN(flags);
      assert((incr > 0 && oldlen+incr < 32) || (incr < 0 && oldlen >= (unsigned int)(-incr)));
      *fp = DSTR_TYPE_5 | ((oldlen+incr) << DSTR_TYPE_BITS);
      len = oldlen+incr;
      break;
    case DSTR_TYPE_8: {
      DSTR_TYPE_VAR(8, s);
      assert((incr >= 0 && sh->alloc-sh->len >= incr) || (incr < 0 && sh->len >= (unsigned int)(-incr)));
      len = (sh->len += incr);
      break;
    }
    case DSTR_TYPE_16: {
      DSTR_TYPE_VAR(16, s);
      assert((incr >= 0 && sh->alloc-sh->len >= incr) || (incr < 0 && sh->len >= (unsigned int)(-incr)));
      len = (sh->len += incr);
      break;
    }
    case DSTR_TYPE_32: {
      DSTR_TYPE_VAR(32, s);
      assert((incr >= 0 && sh->alloc-sh->len >= (unsigned int)incr) || (incr < 0 && sh->len >= (unsigned int)(-incr)));
      len = (sh->len += incr);
      break;
    }
    case DSTR_TYPE_64: {
      DSTR_TYPE_VAR(64, s);
      assert((incr >= 0 && sh->alloc-sh->len >= (uint64_t)incr) || (incr < 0 && sh->len >= (uint64_t)(-incr)));
      len = (sh->len += incr);
      break;
    }
    default: len = 0;
  }
  s[len] = '\0';
}

str dstrgrowzero(str s, size_t len) {
  size_t curlen = dstrlen(s);
  if (len <= curlen) return s;
  s = dstrMakeRoomFor(s, len-curlen);
  if (s == NULL) return NULL;

  memset(s+curlen,0,(len-curlen+1));
  dstrsetlen(s, len);
  return s;
}

str dstrcatlen(str s, const void *t, size_t len);
str dstrcat(str s, const char *t, size_t len);
str dstrcatstr(str s, const str t);
str dstrcpylen(str s, const char *t, size_t len);
str dstrcpy(str s, const char *t);

str fstrcatvprintf(str s, const char *fmt, va_list ap);
#ifdef __GNUC__
str dstrcatprintf(str s, const char *fmt, ...)
  __attribute__((format(printf, 2, 3)));
#else
str dstrcatprintf(str s, const chat *fmt, ...);
#endif

str dstrcatfmt(str s, char const *fmt, ...);
str dstrtrim(str s, const char *cset);
void dstrrange(str s, ssize_t start, ssize_t end);
int dstrcmp(const str s1, const str s2);
str *dstrsplitlen(const char *s, ssize_t len, const char *sep, int seplen, int *count);
void dstrfreesplitres(str *tokens, int count);
void dstrtolower(str s);
void dstrtoupper(str s);
str dstrfromlonglong(long long value);
str dstrcatrepr(str s, const char *p, size_t len);
str *dstrsplitargs(const char *line, int *argc);
str dstrmapchars(str s, const char *from, const char *to, size_t setlen);
str dstrjoin(char **argv, int argc, char *sep);
str dstrjoindstr(str *argv, int argc, const char *sep, size_t seplen);


void *dstr_malloc(size_t size);
void *dstr_realloc(void *ptr, size_t size);
void dstr_free(void *ptr);


// int main(void) {
//   struct dstr_5 *str = malloc(sizeof(struct dstr_5));
//   str->flag = 0xF0;
//   char *s = (char*)(str+sizeof(struct dstr_5));
//   printf("len: %zu\n", dstrlen(s));
// }
