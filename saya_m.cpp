#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unordered_map>
#define P1 1000000000
#define P2 100000
using namespace std;
unordered_map<int, int> a;
int w[P2];
void solve() {
  int n = 100000, m = 100000, mk = 1000, mx = 1000;
  printf("%d %d\n", n, m);
  for (int i = 1; i <= n; i++) {
    printf("%d ", rand() % mk + 1);
  }
  // for (int i = 1; i <= n; i++) {
  //     w[i] = i;
  // }
  // random_shuffle(w + 1, w + 1 + n);
  // for (int i = 1; i <= n; i++) {
  //     printf("%d ", i);
  // }
  printf("\n");
  for (int i = 1; i <= m; i++) {
    int op = rand() & 1;
    int tx = rand() % n + 1, ty = rand() % n + 1;
    // int tx=rand()%100+1,ty=n-rand()%100;
    printf("%d %d %d ", op + 1, tx, ty);
    int tk = P1, tt;
    if (op) {
      tk = rand() % mk, tt = rand() % mx;
      // rk=max(rk-3,0);
      // rk=0;
      printf("%d %d", tk, tt);
    }
    printf("\n");
  }
}
int main() {
  srand(time(NULL));
  solve();
  return 0;
}
