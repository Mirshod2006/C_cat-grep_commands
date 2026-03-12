// I included all needed libraries, headers, and intialized all important
// functions and modules s21_cat.h
#include "s21_cat.h"

int main(int argc, char **argv) {
  // By writing below 2 lines, I gave 0 to all variables in
  // LineNumber and Flag
  Flag flag = {0};
  LineNumber lineNumber = {0};
  lineNumber.lineNumber = 1;
  lineNumber.lastBlank = 1;
  take_options(&argc, argv, &flag);
  take_files_and_print(argc, argv, &flag, &lineNumber);
  return 0;
}

void take_options(int *argc, char **argv, Flag *flag) {
  int opt;
  int new_argc = 1;
  for (int i = 1; i < *argc; i++) {
    // this for loop takes some GNU options
    // checking '--'  if exsists
    // compares with those flags and updates them
    if (argv[i][0] == '-' && argv[i][1] == '-') {
      if (strcmp(argv[i], "--number-nonblank") == 0) {
        flag->bflg = 1;
      } else if (strcmp(argv[i], "--number") == 0) {
        flag->nflg = 1;
      } else if (strcmp(argv[i], "--squeeze-blank") == 0) {
        flag->sflg = 1;
      }
    } else {
      //  updatings GNU options with nest values
      argv[new_argc++] = argv[i];
    }
  }
  // updating argument counts
  *argc = new_argc;
  while ((opt = getopt(*argc, argv, "benstET?")) != -1) {
    switch (opt) {
      case 'b':
        flag->bflg = 1;
        break;
      case 'e':
        flag->eflg = 1;
        flag->vflg = 1;
        break;
      case 'n':
        flag->nflg = 1;
        break;
      case 's':
        flag->sflg = 1;
        break;
      case 'E':
        flag->eflg = 1;
        break;
      case 'T':
        flag->tflg = 1;
        break;
      case 't':
        flag->tflg = 1;
        flag->vflg = 1;
        break;
      case '?':
        printf("usage: cat [-benstET] [file ...]\n");
        exit(1);
    }
  }
  flag->optind = optind;
}

void take_files_and_print(int argc, char *argv[], Flag *flag,
                          LineNumber *lineNumber) {
  FILE *fp;
  const int bufferSize = 4096;
  char buffer[bufferSize];
  int currentFile = flag->optind;

  if (currentFile == argc ||
      currentFile == 0) {  // checks standart input with argument counts
    print_file(buffer, bufferSize, stdin, flag, lineNumber);
  } else {  // in other cases, takes files
            // iteratively taking files
    while (currentFile < argc) {
      fp = fopen(argv[currentFile], "r");
      if (fp == NULL) {
        fprintf(stderr, "%s: %s: No such file or directory\n", argv[0],
                argv[currentFile]);
        exit(1);
      }
      print_file(buffer, bufferSize, fp, flag, lineNumber);
      fclose(fp);
      currentFile++;
    }
  }
}

void print_file(char *buffer, const int bufferSize, FILE *fp, Flag *flag,
                LineNumber *lineNum) {
  while (fgets(buffer, bufferSize, fp)) {
    int len = strlen(buffer);

    if (buffer[len - 1] == '\n') {
      buffer[len - 1] = '\0';
      len--;
    }

    if (flag->sflg) {  // If line is blank, increaments to next line
      int currentLineBlank = (len == 0) ? 1 : 0;
      if (lineNum->lastBlank && currentLineBlank) {
        continue;
      }
      lineNum->lastBlank = currentLineBlank;
    }

    if (flag->bflg) {  // if n and b flags inputted b works
      if (len > 0) {
        printf("%6d\t", lineNum->lineNumber++);
      }
    } else if (flag->nflg) {
      printf("%6d\t", lineNum->lineNumber++);
    }

    if (flag->tflg) {
      int len = strlen(buffer);
      char newbuffer[2 * len + 1];  // Made new buffer because during updating
                                    // the buffer we need increase
      int j = 0;  // character counts
      for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] == '\t') {  // intead only tab we put '^I' two characters
          newbuffer[j++] = '^';
          newbuffer[j++] = 'I';
        } else {
          newbuffer[j++] = buffer[i];
        }
      }
      newbuffer[j] = '\0';        // null-pointer to end buffer
      strcpy(buffer, newbuffer);  // updating our original buffer
    }
    if (flag->eflg) {
      int len = strlen(buffer);
      buffer[len] = '$';       // Puts dollar sign
      buffer[len + 1] = '\0';  // and Ends with null-pointer
    }
    if (flag->vflg) {
      // the same logic can be apply as in tflag
      int len = strlen(buffer);
      char newbuffer[2 * len + 1];
      int j = 0;

      for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] < 32 && buffer[i] != '\n' && buffer[i] != '\t') {
          newbuffer[j++] = '^';
          newbuffer[j++] = buffer[i] + 64;
        } else if (buffer[i] == 127) {
          newbuffer[j++] = '^';
          newbuffer[j++] = '?';
        } else if ((unsigned char)buffer[i] > 127) {
          newbuffer[j++] = 'M';
          newbuffer[j++] = '-';
          newbuffer[j++] = buffer[i] - 128;
        } else {
          newbuffer[j++] = buffer[i];
        }
      }
      newbuffer[j] = '\0';
      strcpy(buffer, newbuffer);
    }
    // At the end processed buffer will outputted
    printf("%s\n", buffer);
  }
}