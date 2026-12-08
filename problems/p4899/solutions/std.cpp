#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int n,m,q;
vector<array<int,3>>g;
int ansnow[N];
vector<int>G[2][N*2];
int tot,fa[N*2],val[2][N*2];
int dfn[2][N*2],out[2][N*2],dfntot;
int fat[2][N*2][22];
int uu[N*2],vv[N*2];
vector<array<int,3>>ev[N*2];
int add[N*2];
struct BIT{
	int tr[N*2];
	inline int lowbit(int x){return x&-x;}
	inline void add(int x,int k){
		while(x<n*2)
			tr[x]+=k,x+=lowbit(x);
	}
	inline int query(int x,int s=0){
		while(x)s+=tr[x],x-=lowbit(x);
		return s;
	}
}bit;
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
void dfs(int x,int fa,int op){
	dfn[op][x]=++dfntot,fat[op][x][0]=fa;
	for(int i=1;i<=20;i++)
		fat[op][x][i]=fat[op][fat[op][x][i-1]][i-1];
	for(int y:G[op][x])
		if(y!=fa)
			dfs(y,x,op);
	out[op][x]=dfntot;
}
void kruskal(bool op){
	sort(g.begin(),g.end(),[&](auto A,auto B){
		if(op)return A[2]<B[2];
		return A[2]>B[2];
	});
	tot=n;
	for(int i=1;i<=n*2;i++)fa[i]=i;
	auto add=[&](int u,int v){
		G[op][u].push_back(v),G[op][v].push_back(u);
	};
	for(auto [u,v,w]:g){
		u=find(u),v=find(v);
		if(u==v)continue;
		val[op][++tot]=w,fa[u]=fa[v]=fa[tot]=tot,add(u,tot),add(v,tot);
	}
	dfntot=0,dfs(tot,0,op);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m>>q;
	for(int i=1,u,v;i<=m;i++)
		cin>>u>>v,u++,v++,g.push_back({u,v,min(u,v)}),uu[i]=u,vv[i]=v;
	kruskal(0);//最大瓶颈,S 走
	g.clear();
	for(int i=1,u,v;i<=m;i++)
		u=uu[i],v=vv[i],g.push_back({u,v,max(u,v)});
	kruskal(1);//最小瓶颈,E 走
	for(int i=1;i<=q;i++){
		int s,e,l,r;cin>>s>>e>>l>>r,s++,e++,l++,r++;
		if(s<l||e>r){ansnow[i]=0;continue;}
		for(int i=20;i>=0;i--)
			if(val[0][fat[0][s][i]]>=l)
				s=fat[0][s][i];
		for(int i=20;i>=0;i--)
			if(fat[1][e][i]&&val[1][fat[1][e][i]]<=r)
				e=fat[1][e][i];
		ev[dfn[0][s]-1].push_back({out[1][e],-1,i});
		ev[dfn[0][s]-1].push_back({dfn[1][e]-1,1,i});
		ev[out[0][s]].push_back({out[1][e],1,i});
		ev[out[0][s]].push_back({dfn[1][e]-1,-1,i});
	}
	for(int i=1;i<=n;i++)
		add[dfn[0][i]]=dfn[1][i];
	for(int i=1;i<n*2;i++){
		if(add[i])bit.add(add[i],1);
		for(auto [y,fl,j]:ev[i])
			ansnow[j]+=bit.query(y)*fl;
	}
	for(int i=1;i<=q;i++)
		cout<<(ansnow[i]>0)<<"\n";
}