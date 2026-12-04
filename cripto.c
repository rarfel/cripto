#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void Slice(const char* str, char* result, size_t start, size_t end) {
    strncpy(result, str + start, end - start);
    result[end-start] = '\0';
}

void ChangeString(char * argv, int shift){
  for(int j = 0; argv[j] != '\0'; j++){
    switch (argv[j]) {
      case 'a':
        if (shift == -1){
          argv[j] = 'z';
          break;
        }
        argv[j]+= shift;
        break;
      case 'e':
        argv[j]+= shift;
        break;
      case 'i':
        argv[j]+= shift;
        break;
      case 'o':
        argv[j]+= shift;
        break;
      case 'u':
        argv[j]+= shift;
        break;
    }
  }
}

void helpMenu(){
  printf("Usage: cripto -[OPTION]... arguments\n");
  printf("-c: change vogals 1 letter up\n");
  printf("-C: change vogals 1 letter down (overrides -c)\n");
  printf("-d: disables change of letters\n");
  printf("-h: print usage and exits\n");
}

int main(int argc, char *argv[]){
  int size = 0;
  int shift = 1;
  bool change = true;
  for(int i = 1; i < argc; i++){
    
    if(argv[i][0] == '-'){
      for(int j = 1; argv[i][j] != '\0'; j++){
        switch(argv[i][j]){
          case 'h':
            helpMenu();
            break;
          case 'c':
            shift = 1;
            break;
          case 'C':
            shift = -1;
            break;
          case 'd':
            change = false;
            break;
         default:
            helpMenu();
            return 1;
        }
      }
      continue;
    }

    if(change){
      ChangeString(argv[i], shift);
    }
  
    size = strlen(argv[i]);

    char *leftHalf = malloc(size * sizeof(char));
    if (leftHalf == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    char *rightHalf = malloc(size * sizeof(char));
    if (rightHalf == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    Slice(argv[i], leftHalf, 0, size/2);

    Slice(argv[i], rightHalf, size/2, size);

    if(size == 1){
      Slice(argv[i], rightHalf, 0, size);
    }

    if(size % 2 != 0){
      Slice(argv[i], rightHalf, size/2 + 1, size);
      rightHalf[size/2] = argv[i][size/2];
    }

    printf("%s%s ", rightHalf, leftHalf);

    free(leftHalf);
    free(rightHalf);
  }
  return 0;
}
