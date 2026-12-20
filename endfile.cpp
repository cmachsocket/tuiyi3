#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define int long long
#define MAXN 100005
using namespace std;
class node {
public:
  int l, r, w, id, su, siz, la, la2;
} t[MAXN];
int root, n, m, tot, a[MAXN], tx, ty, tw, op;
void update(int k) {
  t[k].siz = t[t[k].l].siz + t[t[k].r].siz + 1;
  t[k].su = t[t[k].l].su + t[t[k].r].su + t[k].w;
}
void pushup(int k, int y) {
  if (k) {
    t[k].w += y;
    t[k].su += t[k].siz * y;
    t[k].la += y;
  }
}
void pushdown(int k) {
  if (t[k].la) {
    pushup(t[k].l, t[k].la);
    pushup(t[k].r, t[k].la);
    t[k].la = 0;
  }
  if (t[k].la2) {
    swap(t[k].l, t[k].r);
    t[t[k].l].la2 ^= 1;
    t[t[k].r].la2 ^= 1;
    t[k].la2 = 0;
  }
}
void ssplit(int k, int &x, int &y, int s) {
  if (!k) {
    x = y = 0;
    return;
  }
  pushdown(k);
  if (s > t[t[k].l].siz) {
    x = k;
    ssplit(t[k].r, t[k].r, y, s - t[t[k].l].siz - 1);
  } else {
    y = k;
    ssplit(t[k].l, x, t[k].l, s);
  }
  update(k);
}
int merge(int x, int y) {
  if (!x or !y) {
    return x ^ y;
  }
  if (t[x].id < t[y].id) {
    pushdown(x);
    t[x].r = merge(t[x].r, y);
    update(x);
    return x;
  } else {
    pushdown(y);
    t[y].l = merge(x, t[y].l);
    update(y);
    return y;
  }
}
inline int build(int v) {
  t[++tot].w = v;
  t[tot].la = t[tot].l = t[tot].r = 0;
  t[tot].id = rand() + rand();
  t[tot].su = v;
  t[tot].siz = 1;
  return tot;
}
void qch(int l, int r, int y) {
  int r1 = 0, r2 = 0, r3 = 0;
  ssplit(root, r1, r2, l - 1);
  ssplit(r2, r2, r3, r - l + 1);
  pushup(r2, y);
  root = merge(merge(r1, r2), r3);
}
int qask(int l, int r) {
  int r1 = 0, r2 = 0, r3 = 0, ans;
  ssplit(root, r1, r2, l - 1);
  ssplit(r2, r2, r3, r - l + 1);
  ans = t[r2].su;
  root = merge(merge(r1, r2), r3);
  return ans;
}
void reserve(int l, int r) {
  int r1 = 0, r2 = 0, r3 = 0;
  ssplit(root, r1, r2, l - 1);
  ssplit(r2, r2, r3, r - l + 1);
  t[r2].la2 ^= 1;
  root = merge(merge(r1, r2), r3);
}
signed main() {
  srand(time(NULL));
  scanf("%lld%lld", &n, &m);
  for (int i = 1; i <= n; i++) {
    scanf("%lld", &a[i]);
    root = merge(root, build(a[i]));
  }
  for (int i = 1; i <= m; i++) {
    scanf("%lld%lld%lld", &op, &tx, &ty);
    if (op == 1) {
      scanf("%lld", &tw);
      qch(tx, ty, tw);
    } else if (op == 2) {
      printf("%lld\n", qask(tx, ty));
    } else if (op == 3) {
      reserve(tx, ty);
    }
  }
  return 0;
}
