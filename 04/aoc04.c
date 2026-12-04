#include <stdio.h>
#include <string.h>

int main() {

  static char buf2[30000];
  static char seen2[30000];
  long total = 0;
  long total2 = 0;
  char seen[256];
  char line[256];
  int len = 0;

  FILE* file = fopen("barcodes.txt", "r");
  if(file == NULL) {
    perror("fopen");
    return 1;
  }


  while(fgets(line, sizeof line, file)){
    line[strcspn(line, "\n")] = '\0';

    int n = strlen(line); 
    if(n == 0) continue;

    memcpy(buf2 + len, line, n);
    len += n;

    for (int p = 1; p <= n; p++){
      memset(seen, '?', p);
      int ok = 1;
      for (int i = 0; i < n; i++) {
        if (line[i] == '?') continue;
        if (seen[i % p] != '?' && seen[i % p] != line[i]) {
          ok = 0; 
          break;
        }
        seen[i % p] = line[i]; 
      }
      if(ok) {
        total += p;
        break;
      }
    }
  }

  fclose(file);
  
  //part 2 

    for (int p = 1; p <= len; p++){
      memset(seen2, '?', p);
      int ok = 1;
      for (int i = 0; i < len; i++) {
        if (buf2[i] == '?') continue;
        if (seen2[i % p] != '?' && seen2[i % p] != buf2[i]) {
          ok = 0; 
          break;
        }
        seen2[i % p] = buf2[i]; 
      }
      if(ok) {
        total2 += p;
        break;
      }
    }

  printf("%ld\n", total);
  printf("%ld\n", total2);

  return 0;
}

