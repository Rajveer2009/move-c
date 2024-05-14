#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void move(char *file_name, char *destination) {
  // check if destination exists
  DIR *dir = opendir(destination);
  if (dir) {
    closedir(dir);
  } else {
    printf("directory not found or unable to open\n");
    exit(1);
  }

  // define variable for give file_name
  FILE *file;

  // open file
  file = fopen(file_name, "r");
  if (file == NULL) {
    printf("unable to read file\n");
    exit(1);
  }

  // get size of file
  fseek(file, 0L, SEEK_END);
  size_t size = ftell(file);

  fclose(file);

  // buffer for file contents
  char buffer[size];

  // reopen file_name
  file = fopen(file_name, "r");
  if (file == NULL) {
    printf("unable to read file\n");
    exit(1);
  }

  // read file and store contents to buffer
  fread(buffer, sizeof(char), sizeof(buffer), file);

  fclose(file);

  // defining new file path
  char *new_file_name = destination;
  strcat(new_file_name, "/");
  strcat(new_file_name, file_name);

  // open new_file at destination
  FILE *new_file = fopen(new_file_name, "w");
  if (new_file == NULL) {
    printf("unable to create new file\n");
    exit(1);
  }

  // write to new_file
  fwrite(buffer, sizeof(char), sizeof(buffer), new_file);

  fclose(new_file);

  // remove old file
  remove(file_name);
}

int main(int argc, char *argv[]) {
  move(argv[1], argv[2]);

  return 0;
}
