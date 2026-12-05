#include <stdio.h>
#include <string.h>
#include <stdlib.h>

enum {
  APPEND,
  MUL,
  DIV, 
  REPLACE, 
  OCT, 
  BKSP
};

typedef struct{
  int type; 
  int a; 
  int b;
} Button;

long long press(long long v, Button btn) {
  char buf[32];
  switch (btn.type) {
    case MUL:
      return v * btn.a;
    case DIV:
      return v / btn.a;
    case BKSP:
      return v/10;
    case OCT: 
      sprintf(buf, "%llo", v);
      return strtoll(buf, NULL, 10);
    case APPEND:
      if (v == 0) {
        return btn.a;
      }
      sprintf(buf, "%lld%d", v, btn.a);
      return strtoll(buf, NULL, 10);
    case REPLACE:
      sprintf(buf, "%lld",v);
      for (int i = 0; buf[i] != '\0'; i++) {
        if(buf[i] == '0' + btn.a){
          buf[i] = '0' + btn.b;
        }
      }
      return strtoll(buf, NULL, 10);
  }
  return v;
}

int cmp(const void *x, const void *y) {
    long long a = *(long long *)x, b = *(long long *)y;
    return (a > b) - (a < b);
}

int main() {
  Button buttons[20];
  int nb = 0;
  int a, b = 0;
  static long long all[2000];
  int na = 0;
  long long cur[1000];
  long long next [1000];
  int nc = 1;
  int nn = 0;
  long long sum = 0;
  //part2 declarations
  long long sum2 = 0;
  int head = 0;
  int tail = 0;
  static char seen[10000];
  seen[0] = 1;
  static int queue[10000];
  queue[tail++] = 0;

  cur[0] = 0;
  all[na++] = 0;

  FILE* file = fopen("buttons.txt", "r");
  if (file == NULL) {
    perror("fopen");
    return 1;
  }

  char tok[16];
  while(fscanf(file, " [%15[^]]]", tok) == 1) {
    if (strcmp(tok, "oct") == 0) {
      buttons[nb++] = (Button){OCT,0,0};
    }
    else if (strcmp(tok, "bksp") == 0) {
      buttons[nb++] = (Button){BKSP,0,0};
    }
    else if (tok[0] == '*') {
      buttons[nb++] = (Button){MUL, atoi(tok+1), 0};
    }
    else if (tok[0] == '/') {
      buttons[nb++] = (Button){DIV, atoi(tok+1), 0};
    }
    else if(sscanf(tok, "%d->%d", &a, &b) == 2){
      buttons[nb++] = (Button){REPLACE, a, b};
    }
    else {
      buttons[nb++] = (Button){APPEND, atoi(tok), 0};
    }
  }
  fclose(file);

  for (int r = 0; r < 3; r++) {
    nn = 0;
    for(int i = 0; i < nc; i++) {
      for(int j = 0; j < nb; j++) {
        long long x = press(cur[i], buttons[j]);
        next[nn++] = x;
        all[na++] = x;
      }
    }
    memcpy(cur, next, nn * sizeof(long long));
    nc = nn;
  }

  qsort(all, na, sizeof(long long), cmp);
  for (int i = 0; i < na; i++) {
    if(i == 0 || all[i] != all[i-1]) sum += all[i];
  }

  printf("%lld\n", sum);

  //part 2:

  while(head < tail) {
    int v = queue[head++];
    for(int j = 0; j < nb; j++) {
      long long x = press(v, buttons[j]);
      if (x > 9999) continue;
      if (!seen[x]) {
        seen[x] = 1;
        queue[tail++] = x; 
      }
    }
  }
  for(int i = 0; i < 10000; i++) {
    if(seen[i]) sum2+=i;
  }

  printf("%lld\n", sum2);

  return 0;
}
