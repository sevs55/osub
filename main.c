#include <curl/curl.h>
#include <curl/easy.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CJSON_IMPLEMENTATION
#include "libs/cJSON.h"
#include "libs/folderreader.h"

typedef struct {
  FILE *fp;
} FileStream;

typedef struct {
#define MAX_ARGS 128
  char title[MAX_ARGS];
  char mapper[MAX_ARGS];
  char status[MAX_ARGS];
  char mod[MAX_ARGS];
  char artist[MAX_ARGS];
} Args;

void parse_arguments(int argc, char **argv, Args *args) {
  memset(args, 0, sizeof(Args));

  int i = 1;

  // title
  while (i < argc && argv[i][0] != '-') {

    if (strlen(args->title) > 0)
      strcat(args->title, " ");

    strcat(args->title, argv[i]);
    i++;
  }

  while (i < argc) {

    char *target = NULL;

    if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--artist") == 0)
      target = args->artist;

    else if (strcmp(argv[i], "-mpr") == 0 || strcmp(argv[i], "--mapper") == 0)
      target = args->mapper;

    else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--status") == 0)
      target = args->status;

    else if (strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "--mod") == 0)
      target = args->mod;

    if (target != NULL) {

      i++;

      while (i < argc && argv[i][0] != '-') {

        if (strlen(target) > 0)
          strcat(target, " ");

        strcat(target, argv[i]);
        i++;
      }

      continue;
    }

    i++;
  }
}

size_t WriteFileData(void *ptr, size_t size, size_t nmemb, void *stream) {
  FileStream *out = (FileStream *)stream;
  if (out && out->fp) {
    return fwrite(ptr, size, nmemb, out->fp);
  }
  return 0;
}

int main(int argc, char **argv) {
  long int id;
  char filename[MAX_PATH_LEN];

  Args args;
  parse_arguments(argc, argv, &args);

  /*
  for test purposes only
   printf("Title : %s\n", args.title);
   printf("Artist: %s\n", args.artist);
   printf("Mapper: %s\n", args.mapper);
   printf("Status: %s\n", args.status);
   */
  char songs_folder[MAX_PATH_LEN];
  get_songs_folder(songs_folder);

  printf("id: ");
  fgets(filename, sizeof(filename), stdin);
  id = atol(filename);

  if (curl_global_init(CURL_GLOBAL_ALL) != 0) {
    fprintf(stderr, "Global init failed\n");
    return 1;
  }

  CURL *curl = curl_easy_init();
  if (curl) {
    char url[512];
    snprintf(url, sizeof(url), "https://mirror.hinamizawa.ai/d/%ld?proxy=true",
             id);

    // Build filename from id
    int written = snprintf(filename, sizeof(filename), "%s" PATH_SEP "%ld.osz",
                           songs_folder, id);

    if(written <= 0 || written >= (int)sizeof(filename)) {
      fprintf(stderr, "Path is too long!\n");
      curl_easy_cleanup(curl);
      curl_global_cleanup();
      return 1;
    }

    FileStream output_file;
    output_file.fp = fopen(filename, "wb");

    if (output_file.fp == NULL) {
      fprintf(stderr, "Could not create file: %s\n", filename);
      curl_easy_cleanup(curl);
      curl_global_cleanup();
      return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteFileData);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &output_file);

    // Fix 2: set User-Agent so mirrors don't block the request
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");

    // Fix 3: limit redirects to avoid infinite loops
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 10L);

    printf("Downloading map: %ld\n\n Please, wait.\n", id);

    CURLcode res = curl_easy_perform(curl);
    fclose(output_file.fp);

    if (res != CURLE_OK) {
      fprintf(stderr, "Download error: %s\n", curl_easy_strerror(res));
      remove(filename); // Delete incomplete file on error
    } else {
      // Fix 4: check HTTP status code
      long http_code = 0;
      curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
      if (http_code == 200) {
        printf("Map successfully saved: %s\n", filename);
      } else {
        fprintf(stderr, "Server returned code: %ld\n", http_code);
        remove(filename); // Delete file if server returned error
      }
    }

    curl_easy_cleanup(curl);
  }

  curl_global_cleanup();
  return 0;
}