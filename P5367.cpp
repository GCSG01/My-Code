#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5,mod=998244353;
int n,a[N];
int fac[N];
int tr[N];
inline int lowbit(int x){return x&-x;}
void update(int x){
	while(x<=n)tr[x]++,x+=lowbit(x);
}
int query(int x,int s=0){
	while(x)s+=tr[x],x-=lowbit(x);
	return s;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n,fac[0]=1;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=n;i++)fac[i]=fac[i-1]*i%mod;
	int ans=1;
	for(int i=1;i<=n;i++)
		ans+=fac[n-i]*(a[i]-1-query(a[i]-1))%mod,ans%=mod,update(a[i]);
	cout<<ans;
}