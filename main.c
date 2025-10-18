#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define LEN_MAX 1024

extern char** environ;
static char* filename = NULL;
static int filename_size = 0;

void add(const char* arg, const char* filename); 
void help();
void search(char* regex, char* file);
void display(char* file);
// void configure(); // change where file is stored

int main(int argc, char* argv[]){
  char* home = getenv("HOME");
  char* location = "/.local/share/quicknotes.txt";
  filename_size = (strlen(home) + strlen(location) + 1 ) * sizeof(char);
  filename = (char*) malloc(filename_size);
  strcpy(filename, home);
  strcat(filename, location);

  // creates empty file
  FILE* fin = fopen(filename, "a");
  if(!fin){
    perror("fopen");
    exit(1);
  }

  if(fclose(fin)) {
    perror("fclose");
    exit(1);
  }

  if (argc == 1){
    // printf("print notes from file that it is store in"); // display
    display(filename);
  }
  if (argc > 1){
    char* arg = argv[1];
    char* arg2 = argv[2];
    if(!strcmp(arg, "-s")){
      search(arg2, filename);
    } else if(!strcmp(arg, "--help")){
      help();
    } else {
      add(arg, filename);
    }
  }
  return 0;
}

void add(const char* arg, const char* filename){
  FILE* fin = fopen(filename, "a");
  if(!fin){
    perror("fopen");
    exit(1);
  }
  //append the note
  if(!fprintf(fin, "%s\n", arg)){
    perror("fprintf");
    exit(1);
  }

  //close file
  if(fclose(fin)) {
    perror("fclose");
    exit(1);
  }
}

void help(){
  printf("Usage: qn \"Remember to go to dentist\"\n");
  printf("       qn -s dentist\n");
  printf("       qn\n");
}

void search(char* regex, char* file){
  char* args[4] = {"", regex, file, NULL};

  char *path = getenv("PATH");
  char* pathpart = strtok(path, ":");
  char fullpath[LEN_MAX];
  while(pathpart != NULL){
    strcpy(fullpath, pathpart);
    strcat(fullpath,"/grep");
    if(!access(fullpath, F_OK)){
      args[0] = fullpath;
      break;
    }
    pathpart = strtok(NULL, ":");
  }
  if (!pathpart){
    fprintf(stderr,"No executable");
  }
  if(!fork()){
    if(execve(args[0], args, environ)){
      perror("execve");
      fprintf(stderr, "Need to install grep!");
      exit(1);
    }
  }else{
    exit(0);
  }
}

void display(char* file){
  char* args[3] = {"", file, NULL};

  char *path = getenv("PATH");
  char* pathpart = strtok(path, ":");
  char fullpath[LEN_MAX];
  while(pathpart != NULL){
    strcpy(fullpath, pathpart);
    strcat(fullpath,"/less");
    if(!access(fullpath, F_OK)){
      args[0] = fullpath;
      break;
    }
    pathpart = strtok(NULL, ":");
  }
  printf("%s", args[0]);
  if (!pathpart){
    fprintf(stderr,"No executable");
  }
  printf("%s", args[0]);
  if(execve(args[0], args, environ)){
    perror("execve");
    fprintf(stderr, "Need to install less!");
    exit(1);
  }
}
