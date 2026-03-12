#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// this is prebuilt function taken from internet
ssize_t my_getline(char **lineptr, size_t *n, FILE *stream) {
  if (!lineptr || !n || !stream) return -1;
  size_t pos = 0;
  int c;

  if (*lineptr == NULL) {
    *n = 128;
    *lineptr = malloc(*n);
    if (!*lineptr) return -1;
  }

  while ((c = fgetc(stream)) != EOF) {
    if (pos + 1 >= *n) {
      *n *= 2;
      *lineptr = realloc(*lineptr, *n);
      if (!*lineptr) return -1;
    }
    (*lineptr)[pos++] = c;
    if (c == '\n') break;
  }
  if (pos == 0 && c == EOF) return -1;

  (*lineptr)[pos] = '\0';
  return pos;
}
#endif