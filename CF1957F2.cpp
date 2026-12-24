#include<bits/stdc++.h>
#define ull unsigned long long
using namespace std;
#ifdef LOCAL
constexpr int N=20;
#else
constexpr int N=1e5+5;
#endif
int n,a[N];
ull val[3][N];
vector<int>g[N];
struct node{
	int lso,rso;
	ull hs[3];
}tr[N*50];
int rt[N],tot;
#define ls(P) tr[P].lso
#define rs(P) tr[P].rso
#define mid ((l+r)>>1)
inline void push_up(int p){
	for(int i=0;i<=2;i++)
		tr[p].hs[i]=tr[ls(p)].hs[i]+tr[rs(p)].hs[i];
}
int update(int l,int r,int lst,int x){
	int p=++tot;
	tr[p]=tr[lst];
	if(l==r){
		for(int i=0;i<=2;i++)
			tr[p].hs[i]+=val[i][x];
		return p;
	}
	if(x<=mid)ls(p)=update(l,mid,ls(lst),x);
	else rs(p)=update(mid+1,r,rs(lst),x);
	return push_up(p),p;
}
vector<int>Ans;
struct path{
	int x,y,z,w;
};
ull hsh(path A,int op){
	return tr[A.x].hs[op]+tr[A.y].hs[op]-tr[A.z].hs[op]-tr[A.w].hs[op];
}
void query(path A,path B,int l,int r,int k){
	if(Ans.size()==k)return ;
	if(hsh(A,0)==hsh(B,0)&&hsh(A,1)==hsh(B,1)&&hsh(A,2)==hsh(B,2))return ;
	if(l==r)
		return Ans.push_back(l),void();
	query({ls(A.x),ls(A.y),ls(A.z),ls(A.w)},{ls(B.x),ls(B.y),ls(B.z),ls(B.w)},l,mid,k);
	query({rs(A.x),rs(A.y),rs(A.z),rs(A.w)},{rs(B.x),rs(B.y),rs(B.z),rs(B.w)},mid+1,r,k);
}
int fa[20][N],dep[N];
void dfs(int x,int ffa){
	rt[x]=update(1,N-5,rt[ffa],a[x]),fa[0][x]=ffa,dep[x]=dep[ffa]+1;
	for(int i=1;i<=19;i++)
		fa[i][x]=fa[i-1][fa[i-1][x]];
	for(int y:g[x])
		if(y!=ffa)dfs(y,x);
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;i>=0;i--)
		if(dep[fa[i][x]]>=dep[y])
			x=fa[i][x];
	if(x==y)return x;
	for(int i=19;i>=0;i--)
		if(fa[i][x]!=fa[i][y])
			x=fa[i][x],y=fa[i][y];
	return fa[0][x];
}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=N-5;i++)val[0][i]=rng(),val[1][i]=rng(),val[2][i]=rng();
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	dfs(1,0);
	int q;cin>>q;
	while(q--){
		int u1,v1,u2,v2,k;cin>>u1>>v1>>u2>>v2>>k;
		int lca1=LCA(u1,v1),lca2=LCA(u2,v2);
		Ans.clear();
		path A={rt[u1],rt[v1],rt[lca1],rt[fa[0][lca1]]};
		path B={rt[u2],rt[v2],rt[lca2],rt[fa[0][lca2]]};
		query(A,B,1,N-5,k);
		cout<<Ans.size();
		for(int i:Ans)cout<<" "<<i;
		cout<<"\n";
	}
}