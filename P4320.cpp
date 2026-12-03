#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5;
int n,m,q;
vector<int>g[N],G[N];
int dfn[N],low[N],dfntot;
int st[N],top;
int dis[N];
int dep[N];
vector<vector<int>>b;
int scc;
void tarjan(int x){
	dfn[x]=low[x]=++dfntot,st[++top]=x;
	for(int y:g[x])
		if(!dfn[y]){
			tarjan(y),low[x]=min(low[x],low[y]);
			if(low[y]==dfn[x]){
				vector<int>tmp;
				while(st[top]!=x)
					tmp.push_back(st[top--]);
				tmp.push_back(x),b.push_back(tmp);
			}
		}
		else low[x]=min(low[x],dfn[y]);
}
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	for(int y:G[x])
		if(y!=fa)
			dis[y]=dis[x]+(y<=n);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	for(int i=1,u,v;i<=m;i++)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	for(int i=1;i<=n;i++)
		if(!dfn[i])tarjan(i);
	scc=n;
	for(auto lis:b){
		scc++;
		for(int x:lis)
			G[scc].push_back(x),G[x].push_back(scc);
	}
	dis[1]=1,dfs(1,0);
	cin>>q;
	while(q--){
		int x,y;cin>>x>>y;
		if(dep[x]<dep[y])swap(x,y);
		cout<<dis[x]-dis[y-1]<<"\n";
	}
}