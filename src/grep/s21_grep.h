#ifndef S21_GREP_H
#define S21_GREP_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// these are buffer sizes
#define MAX_EXPS 1024
#define SIZE 4096

// this flag only made to store flag statuses
typedef struct {
  int eflg;
  int iflg;
  int vflg;
  int cflg;
  int nflg;
  int lflg;
  int hflg;
  int sflg;
  int fflg;
  int oflg;
} Flag;

// Below struct is responsible for collecting Regular Expressions
typedef struct {
  char exps[MAX_EXPS][SIZE];
  size_t count;
  int multi_file;
} Regex;

// take_flags() function is responsible for extracting flags from command-line
// argumnets
void take_flags(int argc, char **argv, Flag *flag, Regex *regex);

// collect_regexes() function collects or accumulates Regular Expressions
// from command-line
void collect_regexes(Regex *regex, const char *name);

void take_files(int argc, char **argv, Regex *regex, Flag *flag);

// collect_regexes() function collects or accumulates Regular Expressions
// from file which is entered after -f flag.
void collect_regexes_from_file(Regex *regex, const char *filename,
                               int is_silent);

// when program is executed with e flag, e flag requires optarg
int find_regex(const char *expression, const char *line, Flag *flag);

#endif
