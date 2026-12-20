#include <algorithm>
#include <stdio.h>
#define MAXN 100005
#define P1 1000000000
#define P2 100000
#define ll long long
using namespace std;
ll n, m, a[MAXN], op, tx, tl, tk, tr, w[MAXN];
ll L, R, K, X, las;
int main() {
  scanf("%lld%lld", &n, &m);
  for (int i = 1; i <= n; i++) {
    scanf("%lld", &a[i]);
  }
  for (int i = 1; i <= m; i++) {
    scanf("%lld", &op);
    scanf("%lld%lld", &L, &R);
    tl = (L + las) % n + 1, tr = (R + las) % n + 1;
    // printf("%lld %lld %lld ?\n", tl, tr, las);
    if (tl > tr)
      swap(tl, tr);
    if (op == 1) {

      ll tmp = 0;
      for (int i = tl; i <= tr; i++) {
        tmp += a[i];
      }
      las = tmp;
      printf("%lld\n", tmp);
      // for (int i = 1; i <= n; i++) {
      //   printf("%lld ", a[i]);
      // }
    } else if (op == 2) {
      scanf("%lld%lld", &K, &X);

      tk = (K + las) % P1, tx = (X + las) % P2 + 1;

      // printf("%lld %lld %lld !\n", tk, tx, las);
      for (int i = tl; i <= tr; i++) {
        if (a[i] == tk)
          a[i] += tx;
      }
      // for (int i = 1; i <= n; i++) {
      //   printf("%lld ", a[i]);
      // }
      // puts("");
    }
  }
  return 0;
}
