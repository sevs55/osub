#include "libs/folderreader.h"
#include <stdio.h>
#include <string.h>
#define CONFIG_FILE "config.txt"

void trim_newline(char *str) { str[strcspn(str, "\n")] = 0; }

int load_songs_folder(char *folder) {
  FILE *fp = fopen(CONFIG_FILE, "r");

  if (!fp)
    return 1;

  fgets(folder, MAX_PATH_LEN, fp);
  fclose(fp);
  trim_newline(folder);
  return 0;
}

int save_songs_folder(const char *folder) {
  FILE *fp = fopen(CONFIG_FILE, "w");

  if (!fp) {
    fprintf(stderr, "Could not save config file!\n");
    return 1;
  }

  fprintf(fp, "%s", folder);
  fclose(fp);
  return 0;
}

void get_songs_folder(char *folder) {

  if (load_songs_folder(folder)) {
    printf("Enter full osu! songs folder path:: ");
    fgets(folder, MAX_PATH_LEN, stdin);

    trim_newline(folder);

    save_songs_folder(folder);

    printf("Songs folder saved succesfully!\n");
  }
}
