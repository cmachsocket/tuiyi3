#include "bits/stdc++.h"
using namespace std;
const int Len = 5e5 + 5;
int n,m,tag[Len << 2],p[Len],a[Len],stk[Len],tp,nt[Len];
#define ls(p) (p << 1)
#define rs(p) (p << 1 | 1)
inline void push_down(int p)
{
	if(tag[p])
	{
		tag[ls(p)] = max(tag[ls(p)] , tag[p]) , tag[rs(p)] = max(tag[rs(p)] , tag[p]);
		tag[p] = 0;
	}
}
void build(int p,int l,int r)
{
	if(l == r)
	{
		tag[p] = (nt[0] <= l && l <= nt[nt[0]] - 1);
		return;
	}
	int mid = (l + r) >> 1;
	build(ls(p) , l , mid);
	build(rs(p) , mid + 1 , r);
}
void update(int p,int l,int r,int nl,int nr,int w)
{
	if(nl > nr) return;
	if(nl <= l && nr >= r)
	{
		tag[p] = max(tag[p] , w);
		return;
	}
	push_down(p);
	int mid = (l + r) >> 1;
	if(nl <= mid) update(ls(p) , l , mid , nl , nr , w);
	if(nr > mid) update(rs(p) , mid + 1 , r , nl , nr , w);
}
int Q(int p,int l,int r,int idx)
{
	if(l == r) return tag[p];
	push_down(p);
	int mid = (l + r) >> 1;
	if(idx <= mid) return Q(ls(p) , l , mid , idx);
	return Q(rs(p) , mid + 1 , r , idx);
}
bool cmp(int x,int y){return (a[x] < a[y]) || (a[x] == a[y] && x < y);}
int main()
{
	scanf("%d",&n);
	for(int i = 1 ; i <= n ; i ++) scanf("%d",&a[i]);
	for(int i = 1 ; i <= n ; i ++) p[i] = i;
	sort(p + 1 , p + 1 + n , cmp);
	for(int i = n ; i >= 0 ; i --)
	{
		while(tp && a[i] > a[stk[tp]]) tp --;
		nt[i] = (tp ? stk[tp] : n + 1);
		stk[++ tp] = i;
	}
	int as = 0;
	build(1 , 1 , n);
	for(int i = 1 ; i <= n ; i ++)
	{
		int now = p[i],w = Q(1 , 1 , n , now);
		as = max(as , w);
		if(w) update(1 , 1 , n , nt[now] , nt[nt[now]] - 1 , w + 1);
	}
	printf("%d\n",as);
	return 0;
}
