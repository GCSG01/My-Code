#include<bits/stdc++.h>
using namespace std;
const int N=5e5+5;
int n,m,q;
int f[N],cnt;
int dep[N],fa[N][21],st[N][21];
int mx[N],w[N];
int val[N];
array<int,3>e[N];
vector<int>g[N],G[N];
int find(int x){
	return f[x]==x?x:f[x]=find(f[x]);
}
inline void merge(int x,int y){
	f[find(x)]=find(y);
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
void dfs(int x,int ffa){
	fa[x][0]=ffa,dep[x]=dep[ffa]+1;
	for(int y:G[x])
		if(y!=ffa)dfs(y,x);
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m>>q;
	for(int i=1;i<=n;i++)f[i]=i,mx[i]=w[i]=i;
	for(int i=1,u,v;i<=m;i++)
		cin>>u>>v,e[i]={u,v,max(u,v)},g[u].push_back(v),g[v].push_back(u);
	sort(e+1,e+m+1,[](auto A,auto B){return A[2]<B[2];});
	for(int x=1;x<=n;x++){
		for(auto y:g[x])
			if(y<x)mx[x]=max(mx[x],w[find(y)]);
			else mx[x]=max(mx[x],y);
		w[x]=mx[x];
		for(auto y:g[x])
			if(y<x&&find(x)!=find(y))
				w[find(y)]=max(w[find(y)],w[find(x)]),merge(x,y);
		st[x][0]=mx[x];
	}
	cnt=n;
	auto add=[](int u,int v){G[u].push_back(v),G[v].push_back(u);};
	for(int i=1;i<=n;i++)f[i]=i;
	for(int i=1;i<=m;i++)
		if(find(e[i][0])!=find(e[i][1])){
			int fu=find(e[i][0]),fv=find(e[i][1]);
			cnt++,f[cnt]=cnt,add(cnt,fu),add(cnt,fv),val[cnt]=e[i][2];
			merge(e[i][0],cnt),merge(e[i][1],cnt);
		}
	dfs(cnt,0);
	for(int i=1;i<=20;i++){
		for(int j=1;j<=cnt;j++)
			fa[j][i]=fa[fa[j][i-1]][i-1];
		for(int j=1;j<=n;j++)
			st[j][i]=st[st[j][i-1]][i-1];
	}
	while(q--){
		int x,y;cin>>x>>y;
		int mx=val[LCA(x,y)],ans=1;
		if(x<mx){
			for(int k=20;k>=0;k--)
				if(st[x][k]&&st[x][k]<mx)
					ans+=1<<k,x=st[x][k];
			ans++;
		}
		cout<<ans<<"\n";
	}
}