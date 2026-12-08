#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n,m,q;
vector<int>g[N],G[N];
int dfn[N],low[N],dfntot;
int st[N],top;
int dis[N],dep[N];
int fa[N][21];
int scc;
inline void update(int x,int y){G[x].push_back(y),G[y].push_back(x);}
void tarjan(int x){
	dfn[x]=low[x]=++dfntot,st[++top]=x;
	for(int y:g[x])
		if(!dfn[y]){
			tarjan(y),low[x]=min(low[x],low[y]);
			if(low[y]==dfn[x]){
				scc++;
				while(st[top]!=y)
					update(st[top--],scc);
				update(st[top--],scc),update(x,scc);
			}
		}
		else low[x]=min(low[x],dfn[y]);
}
void dfs(int x,int ffa){
	dep[x]=dep[ffa]+1,fa[x][0]=ffa;
	for(int i=1;i<=20;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int y:G[x])
		if(y!=ffa)
			dis[y]=dis[x]+(y<=n),dfs(y,x);
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y])
			x=fa[x][i];
	if(x==y)return x;
	for(int i=20;i>=0;i--)
		if(fa[x][i]!=fa[y][i])
			x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m,scc=n;
	for(int i=1,u,v;i<=m;i++)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	for(int i=1;i<=n;i++)
		if(!dfn[i])tarjan(i);
	dis[1]=1,dfs(1,0);
	cin>>q;
	while(q--){
		int x,y;cin>>x>>y;
		int lca=LCA(x,y);
		cout<<dis[x]+dis[y]-dis[lca]*2+(lca<=n)<<"\n";
	}
}