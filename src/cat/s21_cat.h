#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Below data type have been created to store all flags, also T and E flags
typedef struct {
  int bflg;
  int eflg;
  int nflg;
  int sflg;
  int tflg;
  int vflg;
  int optind;
} Flag;

// This data type made to take the track of linenumbers
typedef struct {
  int lastBlank;
  int lineNumber;
} LineNumber;

// Below function extracts all flags, and updates argv and argc
void take_options(int *argc, char **argv, Flag *flag);

// Extractys files and prints them
void take_files_and_print(int argc, char *argv[], Flag *flag,
                          LineNumber *lineNumber);

// Works inside of take_files_and_print() function and made to take data in
// portions
void print_file(char *buffer, const int bufferSize, FILE *fp, Flag *flag,
                LineNumber *lnum);

#endif
