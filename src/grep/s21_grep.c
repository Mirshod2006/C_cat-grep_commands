#include "s21_grep.h"

#include "../common/common.h"

int main(int argc, char **argv) {
  Flag flag = {0};
  Regex *regex_param = calloc(1, sizeof(Regex));

  if (!regex_param) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(1);
  }

  take_flags(argc, argv, &flag, regex_param);
  take_files(argc, argv, regex_param, &flag);
  free(regex_param);
  return 0;
}

void take_flags(int argc, char *argv[], Flag *flag, Regex *regex_param) {
  int opt;
  while ((opt = getopt(argc, argv, "ce:f:hilnosv")) !=
         -1) {      // meaning of ':' after e and f
    switch (opt) {  // they require argument
      case 'c':
        flag->cflg = 1;
        break;
      case 'e':
        flag->eflg = 1;
        collect_regexes(regex_param, optarg);  // in this line optarg = filename
        break;
      case 'f':
        flag->fflg = 1;
        collect_regexes_from_file(
            regex_param, optarg, flag->sflg);  // in this line optarg = filename
        break;
      case 'h':
        flag->hflg = 1;
        break;
      case 'i':
        flag->iflg = 1;
        break;
      case 'l':
        flag->lflg = 1;
        break;
      case 'n':
        flag->nflg = 1;
        break;
      case 'o':
        flag->oflg = 1;
        break;
      case 's':
        flag->sflg = 1;
        break;
      case 'v':
        flag->vflg = 1;
        break;
      default:
        if (!flag->sflg) {  // outputs for potetial errors
          fprintf(stderr, "s21_grep: %c option does not exist!\n", opt);
          printf("Usage: ./s21_grep -[cefhilnosv] <regex> <filename>\n");
        }
        exit(1);
    }
  }

  // If special flags are not used to take regular expressions below
  // if-statement collects!
  if (!flag->eflg && !flag->fflg && optind < argc)
    collect_regexes(regex_param, argv[optind++]);
}

void collect_regexes(Regex *regex_param, const char *name) {
  if (regex_param && name &&
      regex_param->count < MAX_EXPS) {  // If all parameters exsists
                                        // and counts smaller than maximum count
    size_t copy_len =
        (strlen(name) < SIZE - 1)
            ? strlen(name)
            : SIZE - 1;  // copy_len takes
                         // lenght of name or if lenght exeeds it takes SIZE - 1
    strncpy(regex_param->exps[regex_param->count], name, copy_len);
    regex_param->exps[regex_param->count][copy_len] = '\0';
    regex_param->count++;
  }
}

void collect_regexes_from_file(Regex *regex_param, const char *filename,
                               int is_silent) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {           // checks exsistence of file
    if (!is_silent) {  // if silent mode it does not show any error
      fprintf(stderr, "s21_grep: %s: File does not exist!\n", filename);
      exit(EXIT_FAILURE);
    }
    return;
  }

  char *line = NULL;
  size_t line_size = 0;
  ssize_t read;
  while ((read = my_getline(&line, &line_size, fp)) != -1) {
    if (read > 0 && line[read - 1] == '\n') line[read - 1] = '\0';
    collect_regexes(regex_param, line);
  }

  free(line);
  fclose(fp);
}

void take_files(int argc, char *argv[], Regex *regex_param, Flag *flag) {
  FILE *fp;
  regex_param->multi_file = (argc - optind) > 1;  // checks file numbers
  for (int i = optind; i < argc; i++) {           // iterates over files
    fp = fopen(argv[i], "r");
    if (!fp) {
      if (!flag->sflg)
        fprintf(stderr, "s21_grep: %s: File does not exist!\n", argv[i]);
      return;
    }
    if (flag->oflg && flag->vflg && !flag->lflg &&
        !flag->cflg) {  // if oflag and vflag used at the same time
      return;
    }

    char *line = NULL;
    size_t len = 0, line_number = 0, match_count = 0;
    ssize_t read;
    while ((read = my_getline(&line, &len, fp)) != -1) {
      line_number++;
      int matched = 0;
      for (size_t j = 0; j < regex_param->count && !matched;
           j++) {  // loops through all regexes
                   // if in this line, matched regex exsists continues
        regex_t regex;
        if (flag->oflg &&
            !flag->vflg) {    // only matched regexes will be outputted
          regmatch_t match;   // stores start and end points of matching regexes
          size_t offset = 0;  // stores lenghts of matching exprressions
          int regex_flags = REG_EXTENDED;            //
          if (flag->iflg) regex_flags |= REG_ICASE;  // ignores case sensativity

          if (regcomp(&regex, regex_param->exps[j], regex_flags)) continue;
          // if regcomp() function does not return 0, continues!
          while (regexec(&regex, line + offset, 1, &match, 0) == 0) {
            matched = 1;
            if (!flag->cflg && !flag->lflg) {  // if c and l flags are entered,
                                               // they should be outputted
              if (!flag->hflg &&
                  regex_param
                      ->multi_file)  // ensuring h flag is not entered and there
                printf("%s:", argv[i]);  // are more than one flag
              if (flag->nflg)
                printf("%zu:",
                       line_number);  // n specified line numbers will be shown
              printf("%.*s\n", (int)(match.rm_eo - match.rm_so),
                     line + offset + match.rm_so);  // only shows offset part
            }
            offset += match.rm_eo;  // updates to the upcoming expression
            if (match.rm_eo == match.rm_so) break;
          }
          regfree(&regex);  // clears regex pointer struct
        } else {
          int result = find_regex(regex_param->exps[j], line, flag);
          matched = (result == 0) !=
                    flag->vflg;  // if oflag == False, (0 == 0) != 0 True
                                 // and if vflag == True, (1 == 0) != 1 True
          if (matched && !flag->cflg && !flag->lflg) {
            if (!flag->hflg && regex_param->multi_file) printf("%s:", argv[i]);
            if (flag->nflg) printf("%zu:", line_number);
            printf("%s", line);
            if (line[strlen(line) - 1] != '\n') printf("\n");
          }
        }
        if (matched) {  // increaments all match counts
          match_count++;
        }
      }
    }
    // if l or c flags are specified, only they should work
    if (flag->lflg && match_count > 0) {
      printf("%s\n", argv[i]);
    } else if (flag->cflg) {
      if (!flag->hflg && regex_param->multi_file) {
        printf("%s:", argv[i]);
      }
      printf("%zu\n", match_count);
    }

    free(line);
    fclose(fp);
  }
}

int find_regex(const char *expression, const char *line, Flag *flag) {
  regex_t regex;
  int regex_flags = REG_EXTENDED;
  if (flag->iflg) regex_flags |= REG_ICASE;

  if (regcomp(&regex, expression, regex_flags) != 0) return -1;
  int result = regexec(&regex, line, 0, NULL, 0);
  regfree(&regex);
  return result;
}
