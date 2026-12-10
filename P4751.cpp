#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
inline void rd(int &x){
	char c=getchar_unlocked();x=0;bool f=0;
	while(c<'0'||c>'9')f|=c=='-',c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
	f?x=-x:0;
}
int n,m,a[N];
vector<int>g[N];
int siz[N],fat[N],son[N];
int dfn[N],id[N],key[N];
struct mat{
	int a[2][2];
	inline void init(){
		memset(a,-0x3f,sizeof a);
	}
	inline int * operator[](int x){return a[x];}
	inline const int * operator[](int x)const{return a[x];}
	inline mat operator*(mat b){
		mat c;
		c[0][0]=max(a[0][0]+b[0][0],a[0][1]+b[1][0]);
		c[0][1]=max(a[0][0]+b[0][1],a[0][1]+b[1][1]);
		c[1][0]=max(a[1][0]+b[0][0],a[1][1]+b[1][0]);
		c[1][1]=max(a[1][0]+b[0][1],a[1][1]+b[1][1]);
		return c;
	}
	inline int val(){
		return max({a[0][0],a[0][1],a[1][0],a[1][1]});
	}
};
int vis[N],stk[N],fa[N];
int pt[N][2];
mat w[N],mul[N];
#define ls(P) pt[P][0]
#define rs(P) pt[P][1]
inline void add(int x,int y,int op){
	w[x][1][0]+=mul[y].val()*op;
	w[x][0][0]+=mul[y].val()*op;
	w[x][0][1]+=max(mul[y][0][0],mul[y][1][0])*op;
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
	w[x][0][1]+=k-a[x],a[x]=k;
	for(;x;x=fa[x])
		if(fa[x]&&ls(fa[x])!=x&&rs(fa[x])!=x){
			int f=fa[x];
			add(f,x,-1),push_up(x),add(f,x,1);
		}
		else push_up(x);
}
void dfs(int x,int fa){
	siz[x]=1,fat[x]=fa;
	for(int y:g[x])
		if(y!=fa)
			dfs(y,x),siz[x]+=siz[y],son[x]=siz[y]>siz[son[x]]?y:son[x];
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	rd(n),rd(m);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=1,u,v;i<n;i++)
		rd(u),rd(v),g[u].push_back(v),g[v].push_back(u);
	dfs(1,0);
	mul[0].init(),mul[0][0][0]=mul[0][1][1]=0;
	for(int i=1;i<=n;i++)w[i].init(),w[i][0][1]=a[i],w[i][0][0]=w[i][1][0]=0;
	int root=build(1),lst=0;
	while(m--){
		int x,w;rd(x),rd(w),x^=lst;
		update(x,w);
		cout<<(lst=mul[root].val())<<"\n";
	}
}