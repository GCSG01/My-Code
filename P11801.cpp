#include<bits/stdc++.h>
using namespace std;
const int N=5e5+5;
int n,m,q;
vector<array<int,3>>e;
vector<int>g[N],G[N];
int fa[N],tot;
int val[N];
int dfn[N],dfntot,out[N];
int mx[N],dep[N];
int st[22][N];
int sf[22][N];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
void kruskal(){
	sort(e.begin(),e.end(),[](auto A,auto B){
		return A[2]<B[2];
	});
	for(int i=1;i<=n;i++)fa[i]=i;
	tot=n;
	auto add=[](int u,int v){G[u].push_back(v),G[v].push_back(u);};
	for(auto [u,v,w]:e){
		u=find(u),v=find(v);
		if(u==v)continue;
		val[++tot]=w,fa[u]=fa[v]=fa[tot]=tot,add(u,tot),add(v,tot);
	}
}
void dfs(int x,int fa){
	dfn[x]=++dfntot,dep[x]=dep[fa]+1,mx[x]=x,sf[0][x]=fa;
	for(int y:G[x])
		if(y!=fa)
			dfs(y,x),mx[x]=val[mx[y]]>val[mx[x]]?mx[y]:mx[x];
	for(int y:g[x])
		if(val[y]>val[mx[x]])
			mx[x]=y;
	out[x]=dfntot;
}
void build(){
	for(int i=1;i<=tot;i++)st[0][i]=mx[i];
	for(int i=1;i<=20;i++)
		for(int j=1;j<=tot;j++)
			st[i][j]=st[i-1][st[i-1][j]],sf[i][j]=sf[i-1][sf[i-1][j]];
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--)
		if(dep[sf[i][x]]>=dep[y])
			x=sf[i][x];
	if(x==y)return x;
	for(int i=20;i>=1;i--)
		if(sf[i][x]!=sf[i][y])
			x=sf[i][x],y=sf[i][y];
	return sf[0][x];
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m>>q;
	for(int i=1,u,v;i<=m;i++)
		cin>>u>>v,g[u].push_back(v),g[v].push_back(u),e.push_back({u,v,max(u,v)});
	kruskal();
	dfs(tot,0);
	build();
	while(q--){
		int s,t;cin>>s>>t;
		int mx=val[LCA(s,t)],ans=0;
		for(int i=20;i>=0;i--)
			if(st[i][s]&&val[st[i][s]]<mx)
				s=st[i][s],ans+=(1<<i);
		cout<<(ans+1)<<"\n";
	}
}