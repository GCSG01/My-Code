#include<bits/stdc++.h>
#define int long long
using namespace std;
const int V=1e9;
#ifdef LOCAL
constexpr int N=20;
#else
constexpr int N=2e5+5;
#endif
int n,m,k,a[N];
struct node{
	int lson,rson,cnt,sum;
}tr[N*50];
int tot;
#define ls(P) tr[P].lson
#define rs(P) tr[P].rson
#define mid ((l+r)>>1)
inline void push_up(int p){
	tr[p].cnt=tr[ls(p)].cnt+tr[rs(p)].cnt,tr[p].sum=tr[ls(p)].sum+tr[rs(p)].sum;
}
void update(int l,int r,int &p,int x,int k){
	if(!p)p=++tot;
	if(l==r)return tr[p].cnt+=k,tr[p].sum+=x*k,void();
	if(x<=mid)update(l,mid,ls(p),x,k);
	else update(mid+1,r,rs(p),x,k);
	push_up(p);
}
int query(int l,int r,int p,int k){
	if(l==r)return k*l;
	if(tr[ls(p)].cnt<k)return tr[ls(p)].sum+query(mid+1,r,rs(p),k-tr[ls(p)].cnt);
	return query(l,mid,ls(p),k);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m>>k;
	for(int i=1;i<=n;i++)cin>>a[i];
	int root=0;
	for(int i=1;i<=m;i++)update(1,V,root,a[i],1);
	cout<<query(1,V,root,k);
	for(int i=2;i+m-1<=n;i++)
		update(1,V,root,a[i-1],-1),update(1,V,root,a[i+m-1],1),cout<<" "<<query(1,V,root,k);
}