#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int n,m,a[N];
vector<int>g[N];
int son[N],siz[N];
int dfn[N],id[N];
int top[N],ed[N];
int fat[N];
int cntv;
int F[N][2];
struct mat{
	int a[2][2];
	mat(){
		memset(a,-0x3f,sizeof a);
	}
	inline int * operator[](int x){return a[x];}
	inline const int * operator[](int x)const{return a[x];}
	inline mat operator*(mat b){
		mat c;
		for(int i=0;i<2;i++)
			for(int j=0;j<2;j++)
				c[i][j]=max({c[i][j],a[i][0]+b[0][j],a[i][1]+b[1][j]});
		return c;
	}
}val[N],vec0;
namespace segment_tree{
	mat tr[N<<2];
	#define ls p<<1
	#define rs p<<1|1
	#define mid ((l+r)>>1)
	inline void push_up(int p){
		tr[p]=tr[ls]*tr[rs];
	}
	void build(int l,int r,int p){
		if(l==r)
			return tr[p]=val[dfn[l]],void();
		build(l,mid,ls),build(mid+1,r,rs),push_up(p);
	}
	void update(int l,int r,int p,int pos){
		if(l==r)
			return tr[p]=val[dfn[l]],void();
		if(pos<=mid)update(l,mid,ls,pos);
		else update(mid+1,r,rs,pos);
		push_up(p);
	}
	mat query(int l,int r,int p,int ql,int qr){
		if(ql>qr)return vec0;
		if(ql<=l&&r<=qr)return tr[p];
		if(qr<=mid)return query(l,mid,ls,ql,qr);
		if(ql>mid)return query(mid+1,r,rs,ql,qr);
		return query(l,mid,ls,ql,qr)*query(mid+1,r,rs,ql,qr);
	}
}
void dfs(int x,int fa){
	siz[x]=1,fat[x]=fa;
	for(int y:g[x])
		if(y!=fa)
			dfs(y,x),siz[x]+=siz[y],son[x]=siz[y]>siz[son[x]]?y:son[x];
}
void dfs2(int x,int fa,int Tp){
	dfn[id[x]=++cntv]=x,top[x]=Tp;
	ed[Tp]=max(ed[Tp],cntv);
	F[x][0]=0,F[x][1]=a[x];
	val[x][0][0]=val[x][0][1]=0;
	val[x][1][0]=a[x];
	if(son[x]){
		dfs2(son[x],x,Tp);
		F[x][0]+=max(F[son[x]][0],F[son[x]][1]);
		F[x][1]+=F[son[x]][0];
	}
	for(int y:g[x])
		if(y!=fa&&y!=son[x]){
			dfs2(y,x,y);
			F[x][0]+=max(F[y][0],F[y][1]);
			F[x][1]+=F[y][0];
			val[x][0][0]+=max(F[y][0], F[y][1]);
			val[x][0][1]=val[x][0][0];
			val[x][1][0]+=F[y][0];
		}
}
void update(int x,int w){
	val[x][1][0]+=w-a[x],a[x]=w;
	while(x){
		auto lst=segment_tree::query(1,n,1,id[top[x]],ed[top[x]]);
		segment_tree::update(1,n,1,id[x]);
		auto now=segment_tree::query(1,n,1,id[top[x]],ed[top[x]]);
		x=fat[top[x]];
		val[x][0][0]+=max(now[0][0],now[1][0])-max(lst[0][0],lst[1][0]);
		val[x][0][1]=val[x][0][0];
		val[x][1][0]+=now[0][0]-lst[0][0];
	}
}
inline void rd(int &x){
	char c=getchar_unlocked();x=0;
	bool f=0;
	while(c<'0'||c>'9')f|=c=='-',c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
	f?x=-x:0;
}
inline void print(int x){
	if(x>9)print(x/10);putchar(x%10+'0');
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	rd(n),rd(m);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=1,u,v;i<n;i++)
		rd(u),rd(v),g[u].push_back(v),g[v].push_back(u);
	dfs(1,0);
	dfs2(1,0,1);
	segment_tree::build(1,n,1);
	int lst=0;
	while(m--){
		int x,w;rd(x),rd(w);
		update(x,w);
		auto res=segment_tree::query(1,n,1,id[1],ed[1]);
		cout<<(lst=max(res[0][0],res[1][0]))<<"\n";
	}
}