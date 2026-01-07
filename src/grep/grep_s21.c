#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_line(const char *filename, int argc, const char *buffer,
                int line_number, char operation) {
  if (operation == 'n' && argc > 4) {
    printf("%s:%d:%s", filename, line_number, buffer);
  } else if (operation == 'n' && argc == 4) {
    printf("%d:%s", line_number, buffer);
  } else if (argc > 4) {
    printf("%s:%s", filename, buffer);
  } else {
    printf("%s", buffer);
  }
}

int process(char **argv, int argc) {
  FILE *ftpr;
  int count = 0;
  int i = 3;
  char operation = argv[1][1];

  /* Compile regex once */
  regex_t regex;
  int flags = REG_NOSUB;

  if (operation == 'i')
    flags |= REG_ICASE;

  if (regcomp(&regex, argv[2], flags) != 0) {
    fprintf(stderr, "grep: invalid regular expression\n");
    return -1;
  }

  while ((ftpr = fopen(argv[i], "r")) != NULL) {
    char buffer[256];
    int line_number = 1;

    while (fgets(buffer, sizeof(buffer), ftpr) != NULL) {
      int match = (regexec(&regex, buffer, 0, NULL, 0) == 0);

      if (operation == 'e' && match) {
        print_line(argv[i], argc, buffer, 0, 'e');

      } else if (operation == 'v' && !match) {
        print_line(argv[i], argc, buffer, 0, 'v');

      } else if (operation == 'i' && match) {
        print_line(argv[i], argc, buffer, 0, 'i');

      } else if (operation == 'c' && match) {
        count++;

      } else if (operation == 'l' && match) {
        printf("%s\n", argv[i]);
        break;

      } else if (operation == 'n' && match) {
        print_line(argv[i], argc, buffer, line_number, 'n');

      } else if (operation != 'e' && operation != 'v' && operation != 'i' &&
                 operation != 'c' && operation != 'l' && operation != 'n') {
        fprintf(stderr, "grep: invalid option -- '%s'\n", argv[1]);
        regfree(&regex);
        return -1;
      }

      line_number++;
    }

    fclose(ftpr);
    i++;
  }

  if (operation == 'c') {
    printf("%d\n", count);
  }

  regfree(&regex);
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 3) {
    printf("Usage: %s [OPTIONS] PATTERN FILE...\n", argv[0]);
    return 1;
  }

  /* No options: grep PATTERN FILE */
  if (argc == 3) {
    FILE *ftpr = fopen(argv[2], "r");
    if (!ftpr) {
      printf("grep: %s: No such file or directory\n", argv[2]);
      return 1;
    }

    regex_t regex;
    if (regcomp(&regex, argv[1], REG_NOSUB) != 0) {
      fprintf(stderr, "grep: invalid regular expression\n");
      fclose(ftpr);
      return 1;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), ftpr)) {
      if (regexec(&regex, buffer, 0, NULL, 0) == 0) {
        printf("%s", buffer);
      }
    }

    regfree(&regex);
    fclose(ftpr);
    return 0;
  }

  /* With options */
  if (process(argv, argc) == -1) {
    fprintf(stderr, "Error processing grep command\n");
    return 1;
  }

  return 0;
}
