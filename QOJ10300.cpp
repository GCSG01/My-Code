#include<bits/stdc++.h>
#define int long long
using namespace std;
#ifdef __clang__
constexpr int N=20,V=50,M=100;
#else
constexpr int N=1e5+5,V=1e6,M=4200005;
#endif
struct node{
	int ls,rs,s,c;
}tr[M];
int n,q,fa[N],w[N],rt[N],tot;
int a[N],b[N];
bool vis[N];
#define ls(P) tr[P].ls
#define rs(P) tr[P].rs
#define mid ((l+r)>>1)
inline void push_up(int p){
	tr[p].s=tr[ls(p)].s+tr[rs(p)].s,
	tr[p].c=tr[ls(p)].c+tr[rs(p)].c;
}
void ins(int l,int r,int &p,int x,int s,int c){
	if(!p)p=++tot;
	if(l==r)
		return tr[p].s+=s,tr[p].c+=c,void();
	if(x<=mid)ins(l,mid,ls(p),x,s,c);
	else ins(mid+1,r,rs(p),x,s,c);
	push_up(p);
}
int merge(int x,int y,int l,int r){
	if(!x||!y)return x|y;
	tr[x].s+=tr[y].s,tr[x].c+=tr[y].c;
	if(l==r)return x;
	ls(x)=merge(ls(x),ls(y),l,mid);
	rs(x)=merge(rs(x),rs(y),mid+1,r);
	return push_up(x),x;
}
int findpos(int p,int l,int r,int w,int &s,int &c){
	if(l==r)return l;
	int L=ls(p),ns=s+tr[L].s,nc=c+tr[L].c;
	if((ns-w)*mid-nc>0)
		return findpos(L,l,mid,w,s,c);
	s=ns,c=nc;
	return findpos(rs(p),mid+1,r,w,s,c);
}
void erasepre(int &p,int l,int r,int x){
	if(!p||l>=x)return;
	if(r<x)return p=0,void();
	erasepre(ls(p),l,mid,x);
	erasepre(rs(p),mid+1,r,x);
	push_up(p);
}
void update(int &p,int w){
	if(!p||V*tr[p].s-tr[p].c<=w*V)
		return p=0,void();
	int s=0,c=0,t=findpos(p,1,V,w,s,c);
	erasepre(p,1,V,t);
	ins(1,V,p,t,s-w,c);
}
array<int,2>query(int p,int l,int r,int x){
	if(!p||l>x)return {0,0};
	if(r<=x)return {tr[p].s,tr[p].c};
	auto A=query(ls(p),l,mid,x);
	auto B=query(rs(p),mid+1,r,x);
	return {A[0]+B[0],A[1]+B[1]};
}
inline void insert(int u){
	ins(1,V,rt[u],a[u]+1,b[u],a[u]*b[u]);
}
inline int rd(){
	char c=getchar_unlocked();int x=0;
	while(c<'0'||c>'9')c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
	return x;
}
void update(int l,int r,int p){
	
}
signed main(){
	n=rd();
	for(int i=1;i<=n;i++)a[i]=rd();
	for(int i=1;i<=n;i++)b[i]=rd();
	for(int i=2;i<=n;i++)fa[i]=rd(),w[i]=rd();
	q=rd();
	int now=n,lst=0;
	while(q--){
		int x=rd(),y=rd()^lst;
		while(now>x){
			if(!vis[now])vis[now]=1,insert(now);
			update(rt[now],w[now]);
			rt[fa[now]]=merge(rt[fa[now]],rt[now],1,V);
			rt[now--]=0;
		}
		if(!vis[x])vis[x]=1,insert(x);
		auto res=query(rt[x],1,V,y);
		lst=y*res[0]-res[1];
		cout<<lst<<"\n";
	}
}