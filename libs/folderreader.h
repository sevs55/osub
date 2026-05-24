#ifndef FOLDERREADER_H
#define FOLDERREADER_H

#define MAX_PATH_LEN 1024

#ifdef _WIN32
#define PATH_SEP "\\"
#else
#define PATH_SEP "/"
#endif

void trim_newline(char *str);
int load_songs_folder(char *folder);
int save_songs_folder(const char *folder);
void get_songs_folder(char *folder);

#endif