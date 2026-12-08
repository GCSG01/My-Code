#include<bits/stdc++.h>
using namespace std;
const int N=5e5+5,V=1e3+5;
int sum[V][V];
int n,m,a[N];
int t[N];
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],t[i]+=a[i];
	for(int i=1;i<V;i++)
		for(int j=1;j<=n;j++)
			sum[i][j%i]+=a[j];
	while(m--){
		char op;int x,y;
		cin>>op>>x>>y;
		if(op=='A'){
			if(x<V){cout<<sum[x][y]<<"\n";continue;}
			int ans=0;
			for(int i=y;i<=V;i+=x)
				ans+=t[i];
			cout<<ans<<"\n";
		}
		else{
			t[a[x]]--;
			for(int i=1;i<V;i++)
				sum[i][x%i]-=a[x];
			a[x]=y;
			t[a[y]]++;
			for(int i=1;i<V;i++)
				sum[i][x%i]+=a[x];
		}
	}
}