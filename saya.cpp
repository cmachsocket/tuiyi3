#include <algorithm>
#include <cassert>
#include <cmath>
#include <list>
#include <map>
#include <stdio.h>
#define MAXN 100005
#define MAXK 505
#define P1 1000000000
#define P2 100000
#define ll long long
using namespace std;
class node {
public:
  ll s, pos;
  map<ll, int> g;
  int l, r;
} t[MAXK];

class egd {
public:
  ll x, id;
} a[MAXN];

inline bool cmp(egd x, egd y) { return x.x > y.x; }
int n, m, bel[MAXN], sn, tot;
ll op, tl, tr, tk, ty, L, R, K, X, las;
int siz[MAXN], to[MAXN], tail[MAXN];

inline void mkku() {
  for (int i = 1; i <= n; i++) {
    bel[i] = (i - 1) / sn + 1;
    t[bel[i]].s += a[i].x;
  }
  for (int i = 1;; i++) {
    t[i].l = (i - 1) * sn + 1;
    t[i].r = min(i * sn, n);
    sort(a + t[i].l, a + t[i].r + 1, cmp);
    if (t[i].r == n)
      break;
  }
  tot = bel[n];
  for (int i = 1; i <= tot; i++) {
    int father_x = 0;
    for (int j = t[i].l; j <= t[i].r; j++) {
      if (a[father_x].x == a[j].x) {
        to[j - 1] = j;
        tail[father_x] = j;
        siz[father_x]++;
      } else {
        t[i].g.insert(make_pair(a[j].x, j));
        father_x = j;
      }
    }
  }
}

inline ll qask(int l, int r) {
  ll k = bel[l], ans = 0;
  for (auto &[key, head] : t[k].g) {
    for (int i = head; i; i = to[i]) {
      if (l <= a[i].id and a[i].id <= r) {
        ans += key;
      }
    }
  }
  if (bel[l] == bel[r])
    return ans;
  k = bel[r];
  for (auto &[key, head] : t[k].g) {
    for (int i = head; i; i = to[i]) {
      if (l <= a[i].id and a[i].id <= r) {
        ans += key;
      }
    }
  }
  for (int k = bel[l] + 1; k < bel[r]; k++) {
    // printf("%d %d %lld dd\n", t[k].l, t[k].r, t[k].s);
    ans += t[k].s;
  }
  return ans;
}

inline void singal_change(int k, int l, int r) {
  if (t[k].g.find(tk) == t[k].g.end()) {
    return;
  }
  int out_head = 0;
  ll out_key = 0;

  for (auto &[key, head] : t[k].g) {
    if (key == tk) {
      out_head = head, out_key = key;
      break;
    }
  }
  if (out_head) {
    int i = out_head, sze = siz[out_head], pre = 0, flag = 0;
    for (int j = 1; j <= sze; j++) {
      int nxt = to[i];
      if (l <= a[i].id and a[i].id <= r) {
        flag++;
        a[i].x = out_key + ty;
        t[k].s += ty;
        if (flag == sze)
          t[k].g.erase((out_key));
        else if (!pre)
          t[k].g[out_key] = to[i];
        if (pre)
          to[pre] = to[i];
        if (t[k].g.find(a[i].x) != t[k].g.end()) {
          int changed_head = t[k].g[a[i].x];
          to[changed_head] = i;
          to[i] = 0;
          tail[changed_head] = i;
          siz[changed_head]++;
        } else {
          t[k].g.insert(make_pair(a[i].x, i));
          to[i] = 0;
          tail[i] = i;
          siz[i] = 1;
        }
      } else
        pre = i;
      i = nxt;
    }
  }
}

inline void ch(int l, int r) {
  int k = bel[l];
  singal_change(k, l, r);
  if (bel[l] == bel[r])
    return;
  k = bel[r];
  singal_change(k, l, r);
  for (int k = bel[l] + 1; k < bel[r]; k++) {
    if (t[k].g.find(tk) != t[k].g.end()) {
      int shead = t[k].g[tk];
      a[shead].x += ty;
      t[k].s += ty * siz[shead];
      t[k].g.erase(tk);
      if (t[k].g.find(a[shead].x) != t[k].g.end()) {
        int chead = t[k].g[a[shead].x];
        to[tail[chead]] = shead;
        tail[chead] = tail[shead];
      } else {
        t[k].g.insert(make_pair(a[shead].x, shead));
      }
    }
  }
}

int main() {
  // freopen("/home/cmach_socket/code/tuiyi3/x.in", "r", stdin);
  scanf("%d%d", &n, &m);
  sn = sqrt(n);
  for (int i = 1; i <= n; i++) {
    scanf("%lld", &a[i].x);
    tail[i] = i;
    a[i].id = i, siz[i] = 1;
    ;
  }
  mkku();
  for (int i = 1; i <= m; i++) {
    scanf("%lld", &op);
    scanf("%lld%lld", &L, &R);
    tl = (L + las) % n + 1, tr = (R + las) % n + 1;
    // printf("%lld %lld %lld ?\n", tl, tr, las);
    if (tl > tr)
      swap(tl, tr);
    if (op == 1) {
      las = qask(tl, tr);

      printf("%lld\n", las);
      // for (int i = 1; i <= n; i++) {
      //   printf("%lld ", qask(i, i));
      // }
    } else {
      scanf("%lld%lld", &K, &X);
      tk = (K + las) % P1, ty = (X + las) % P2 + 1;
      // printf("%lld %lld %lld !\n", tk, ty, las);
      ch(tl, tr);
      // for (int i = 1; i <= n; i++) {
      //   printf("%lld ", qask(i, i));
      // }
      // puts("");
    }
  }
  // for (int i = 1; i <= n; i++)
  // {
  //     printf("%lld ", qask(i, i));
  // }
  return 0;
}
