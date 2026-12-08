#include<bits/stdc++.h>
// #define int long long
#define ll long long
using namespace std;
const int N=1e6+5;
int n,tot;
ll ans,ansl,ansr;
struct node{
	int ls,rs,val;
}tr[N<<2];
#define ls(P) tr[P].ls
#define rs(P) tr[P].rs
void update(int l,int r,int &p,int k){
	if(!p)p=++tot;
	tr[p].val++;
	if(l==r)return ;
	int mid=(l+r)>>1;
	if(k<=mid)
		update(l,mid,ls(p),k);
	else update(mid+1,r,rs(p),k);
}
void merge(int &x,int y){
	if(!x||!y)
		return x=x+y,void();
	tr[x].val+=tr[y].val;
	ansl+=(ll)tr[rs(x)].val*tr[ls(y)].val;
	ansr+=(ll)tr[ls(x)].val*tr[rs(y)].val;
	merge(ls(x),ls(y)),merge(rs(x),rs(y));
}
void dfs(int &x){
	int now,ls,rs;
	x=0;
	cin>>now;
	if(!now){
		dfs(ls),dfs(rs);
		ansl=ansr=0;
		x=ls,merge(x,rs);
		ans+=min(ansl,ansr);
	}
	else update(1,n,x,now);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	int x=0;
	dfs(x);
	cout<<ans;
}