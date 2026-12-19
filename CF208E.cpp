#include<bits/stdc++.h>
using namespace std;
#ifdef __clang__
constexpr int N=20;
#else
constexpr int N=1e5+5;
#endif
int n,fa[22][N];
vector<int>g[N],a[N];
int dep[N],dfn[N],out[N],tot;
void dfs(int x){
	dep[x]=dep[fa[0][x]]+1,dfn[x]=++tot;
	for(int y:g[x])dfs(y);
	out[x]=tot;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>fa[0][i],g[fa[0][i]].push_back(i);
	for(int i=1;i<=19;i++)
		for(int j=1;j<=n;j++)
			fa[i][j]=fa[i-1][fa[i-1][j]];
	for(int i=1;i<=n;i++)
		if(!fa[0][i])
			dfs(i);
	for(int i=1;i<=n;i++)
		a[dep[i]].push_back(dfn[i]);
	for(int i=1;i<=n;i++)
		sort(a[i].begin(),a[i].end());
	int q;cin>>q;
	for(int i=1;i<=q;i++){
		int d,x,v,k;cin>>x>>v,k=v,d=dep[x];
		if(d<=v){
			cout<<"0 ";continue;
		}
		for(int i=19;i>=0;i--)
			if((1<<i)<=v)
				v-=(1<<i),x=fa[i][x];
		cout<<upper_bound(a[d].begin(),a[d].end(),out[x])-
		lower_bound(a[d].begin(),a[d].end(),dfn[x])-1<<" ";
	}
}