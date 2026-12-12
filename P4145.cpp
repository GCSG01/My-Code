#include<bits/stdc++.h>
#define int long long
const int N=1e5+5;
using namespace std;
int n,m,a[N];
int tr[N<<2];
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
void push_up(int p){
	tr[p]=tr[ls]+tr[rs];
}
void build(int l,int r,int p){
	if(l==r)return tr[p]=a[l],void();
	build(l,mid,ls),build(mid+1,r,rs),push_up(p);
}
void update(int l,int r,int p,int ql,int qr){
	if(tr[p]<=r-l+1)return ;
	if(l==r)
		return tr[p]=max(1ll,(int)sqrt(tr[p])),void();
	if(ql<=mid)update(l,mid,ls,ql,qr);
	if(qr>mid)update(mid+1,r,rs,ql,qr);
	push_up(p);
}
int query(int l,int r,int p,int ql,int qr){
	if(ql<=l&&r<=qr)return tr[p];
	int sum=0;
	if(ql<=mid)sum+=query(l,mid,ls,ql,qr);
	if(qr>mid)sum+=query(mid+1,r,rs,ql,qr);
	return sum;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	build(1,n,1);
	int m;cin>>m;
	while(m--){
		int op,l,r;cin>>op>>l>>r;
		if(l>r)swap(l,r);
		if(!op)update(1,n,1,l,r);
		else cout<<query(1,n,1,l,r)<<"\n";
	}
}