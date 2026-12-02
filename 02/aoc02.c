#include <string.h>
#include <stdio.h>

int main() {

  const char *colors ="roygbv";
  int counts[6] = {0};
  int remainding = 0;
  long total = 0;
  long total2 = 0;
  int cur = 0;
  int cur2 = 0;
  int c = 0;

  FILE* file = fopen("input.txt","r");
  if(file == NULL) {
    perror("fopen");
    return 1;
  }

  while((c = fgetc(file)) != EOF) {
    char* p = strchr(colors, c);

    if (p == NULL) continue;

    int target = p - colors;
    counts[target]++;
    remainding++;
    int jump = target - cur;

    if(jump <= 0){
      jump += 6;
    }

    total += jump;
    cur = target;
  }

  fclose(file);

  while(remainding > 0) {
    for (int i = 0; i <6; i++){
      int color = (cur2 - i + 6) % 6;
      if (counts[color] > 0) {
        total2 += 6-i;
        counts[color]--;
        remainding--;
        cur2 = color;
        break;
      }
    }
  }

  printf("Total travelled distance is: %ld\n", total);
  printf("Maximum distance possible: %ld\n", total2);

  return 0;
}
