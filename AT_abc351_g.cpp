#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5,mod=998244353;
inline void rd(int &x){
	char c=getchar_unlocked();x=0;bool f=0;
	while(c<'0'||c>'9')f|=c=='-',c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
	f?x=-x:0;
}
int n,m,a[N];
vector<int>g[N];
int siz[N],son[N];
int dfn[N],id[N],key[N];
struct mat{
	int a[2][2];
	inline void init(){
		a[0][0]=a[1][1]=1,a[0][1]=a[1][0]=0;
	}
	inline int * operator[](int x){return a[x];}
	inline const int * operator[](int x)const{return a[x];}
	inline mat operator*(mat b){
		mat c{};
		for(int i=0;i<2;i++)
			for(int j=0;j<2;j++)
				for(int k=0;k<2;k++)
					c[i][j]=(c[i][j]+a[i][k]*b[k][j]%mod)%mod;
		return c;
	}
};
int vis[N],stk[N],fa[N];
int pt[N][2];
mat w[N],mul[N];
#define ls(P) pt[P][0]
#define rs(P) pt[P][1]
int qpow(int x,int y,int s=1){
	for(;y;x*=x,x%=mod,y>>=1)
		if(y&1)s*=x,s%=mod;
	return s;
}
int prod[N],cnt0[N];
inline void add(int x,int y,int op){
	int v=mul[y][1][0];
	if(op==1){
		if(!v)cnt0[x]++;
		else prod[x]=prod[x]*v%mod;
	}
	else{
		if(!v)cnt0[x]--;
		else prod[x]=prod[x]*qpow(v,mod-2)%mod;
	}
	w[x][0][0]=cnt0[x]?0:prod[x];
}
inline void push_up(int x){
	mat t=w[x];
	if(ls(x))t=mul[ls(x)]*t;
	if(rs(x))t=t*mul[rs(x)];
	mul[x]=t;
}
inline int init(int l,int r){
	if(l>r)return 0;
	int sum=0;
	for(int i=l;i<=r;i++)sum+=key[stk[i]];
	for(int i=l,res=0;i<=r;i++){
		int x=stk[i];res+=key[x];
		if(res*2>=sum){
			int rs=init(l,i-1),ls=init(i+1,r);
			ls(x)=ls,rs(x)=rs,fa[ls]=fa[rs]=x,push_up(x);
			return x;
		}
	}
}
int build(int x){
	for(int i=x;i;i=son[i])vis[i]=1;
	for(int i=x;i;i=son[i])
		for(int y:g[i])
			if(!vis[y]){
				int tmp=build(y);
				add(i,tmp,1),fa[tmp]=i;
			}
	int top=0;
	for(int i=x;i;i=son[i])stk[++top]=i,key[i]=siz[i]-siz[son[i]];
	return init(1,top);
}
void update(int x,int k){
	w[x][1][0]=a[x]=k;
	for(;x;x=fa[x])
		if(fa[x]&&ls(fa[x])!=x&&rs(fa[x])!=x)
			add(fa[x],x,-1),push_up(x),add(fa[x],x,1);
		else push_up(x);
}
void dfs(int x,int fa){
	siz[x]=1;
	for(int y:g[x])
		if(y!=fa)
			dfs(y,x),siz[x]+=siz[y],son[x]=siz[y]>siz[son[x]]?y:son[x];
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	rd(n),rd(m);
	for(int i=2,f;i<=n;i++)
		rd(f),g[f].push_back(i),g[i].push_back(f);
	for(int i=1;i<=n;i++)rd(a[i]);
	dfs(1,0);
	mul[0][0][0]=mul[0][1][1]=1;
	for(int i=1;i<=n;i++)prod[i]=1,w[i].init(),w[i][0][0]=1,w[i][1][0]=a[i];
	int root=build(1);
	while(m--){
		int x,w;rd(x),rd(w);
		update(x,w);
		cout<<mul[root][1][0]<<"\n";
	}
}