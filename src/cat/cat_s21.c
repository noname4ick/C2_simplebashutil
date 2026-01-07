#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int ac, char **av) {
  if (ac < 2) {
    printf("Usage: %s [OPTION]... [FILE]...\n", av[0]);
    return 1;
  }

  /* Option flags */
  int opt_n = 0; // number all lines
  int opt_b = 0; // number non-blank lines
  int opt_E = 0; // show $ at end of line
  int opt_T = 0; // show tabs as ^I
  int opt_s = 0; // squeeze blank lines

  int i = 1;

  // Parse options
  while (i < ac && av[i][0] == '-') {
    if (strcmp(av[i], "-n") == 0 || strcmp(av[i], "--number") == 0) {
      opt_n = 1;
    } else if (strcmp(av[i], "-b") == 0 ||
               strcmp(av[i], "--number-nonblank") == 0) {
      opt_b = 1;
    } else if (strcmp(av[i], "-E") == 0 || strcmp(av[i], "-e") == 0) {
      opt_E = 1;
    } else if (strcmp(av[i], "-T") == 0 || strcmp(av[i], "-t") == 0) {
      opt_T = 1;
    } else if (strcmp(av[i], "-s") == 0 ||
               strcmp(av[i], "--squeeze-blank") == 0) {
      opt_s = 1;
    } else {
      printf("cat: invalid option -- '%s'\n", av[i]);
      return 1;
    }
    i++;
  }

  int line_count = 1;
  int previous_blank = 0;
  char buffer[256];

  // Process each file
  while (i < ac) {
    FILE *fp = fopen(av[i], "r");
    if (!fp) {
      printf("cat: %s: No such file or directory\n", av[i]);
      i++;
      continue;
    }

    while (fgets(buffer, sizeof(buffer), fp)) {

      /* -s (squeeze blank lines) */
      if (opt_s) {
        if (strcmp(buffer, "\n") == 0) {
          if (previous_blank)
            continue;
          previous_blank = 1;
        } else {
          previous_blank = 0;
        }
      }

      /* -b and -n */
      if (opt_b) {
        if (strcmp(buffer, "\n") != 0) {
          printf("    %d  ", line_count++);
        }
      } else if (opt_n) {
        printf("    %d  ", line_count++);
      }

      /* Print line with -E and -T handling */
      for (int j = 0; buffer[j] != '\0'; j++) {
        if (buffer[j] == '\n') {
          if (opt_E)
            putchar('$');
          putchar('\n');
        } else if (buffer[j] == '\t' && opt_T) {
          printf("^I");
        } else {
          putchar(buffer[j]);
        }
      }
    }

    fclose(fp);
    i++;
  }

  return 0;
}
