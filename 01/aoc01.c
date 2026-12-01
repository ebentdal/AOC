#include <stdio.h>


int main() {

  int cur;
  int best1 = 0, best2 = 0, best3 = 0;
  int c1 = 0, c2 = 0, c3 = 0;
  int least1 = 0, least2 = 0, least3 = 0;
  int v1 = 1000, v2 = 1000, v3 = 1000;

  int counts[1000] = {0};

  FILE* file = fopen("numbers.txt", "r");

  if (file == NULL){
    perror("fopen");
    return 1;
  }

  while (fscanf(file, "%d", &cur) == 1){
    counts[cur]++;
  }

  fclose(file);

  for(int i = 0; i < 1000; i++) {
    if (counts[i] == 0) continue;

    if(counts[i] > c1) {
      best3 = best2;
      c3 = c2;
      best2 = best1;
      c2 = c1;
      best1 = i;
      c1 = counts[i];
    }
    else if (counts[i] > c2) {
      best3 = best2;
      c3 = c2;
      best2 = i;
      c2 = counts[i];
    }
    else if (counts[i] > c3) {
      best3 = i;
      c3 = counts[i];
    }

    if(counts[i] < v1) {
      least3 = least2;
      v3 = v2;
      least2 = least1;
      v2 = v1;
      least1 = i;
      v1 = counts[i];
    }
    else if (counts[i] < v2) {
      least3 = least2;
      v3 = v2;
      least2 = i;
      v2 = counts[i];
    }
    else if (counts[i] < v3) {
      least3 = i;
      v3 = counts[i];
    }
  }
  printf("The highest three are: %d\n", best1*best2*best3);
  printf("The lowest three are: %d\n", least1*least2*least3);

  return 0;
}
