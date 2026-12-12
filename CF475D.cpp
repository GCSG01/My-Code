#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+5;
int gcd(int a,int b){
	return (!a||!b)?a+b:gcd(b,a%b);
}
int n,m,a[N];
int st[22][N],lg[N];
unordered_map<int,int>Ans;
int query(int l,int r){
	int k=lg[r-l+1];
	return gcd(st[k][l],st[k][r-(1<<k)+1]);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i],st[0][i]=a[i];
	for(int i=1;i<=19;i++)
		for(int j=1;j+(1<<i)-1<=n;j++)
			st[i][j]=gcd(st[i-1][j],st[i-1][j+(1<<(i-1))]);
	lg[1]=0;
	for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
	for(int i=1;i<=n;i++){
		int cur=i;
		while(cur<=n){
			int val=query(i,cur);
			int l=cur,r=n,ans=cur;
			while(l<=r){
				int mid=(l+r)>>1;
				if(query(i,mid)==val)l=mid+1,ans=mid;
				else r=mid-1;
			}
			Ans[val]+=ans-cur+1,cur=ans+1;
		}
	}
	cin>>m;
	while(m--){
		int x;cin>>x,cout<<Ans[x]<<"\n";
	}
}