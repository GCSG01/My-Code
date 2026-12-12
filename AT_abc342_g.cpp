#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+5;
int n,a[N];
array<int,3>qu[N];
multiset<pair<int,int>>tr[N<<2];
#define ls (p<<1)
#define rs (p<<1|1)
#define mid ((l+r)>>1)
void build(int l,int r,int p){
	tr[p].clear();
	if(l==r)return ;
	build(l,mid,ls),build(mid+1,r,rs);
}
void insert(int l,int r,int p,int ql,int qr,int x,int id){
	if(r<ql||qr<l)return ;
	if(ql<=l&&r<=qr)
		return tr[p].insert({x,id}),void();
	if(ql<=mid)insert(l,mid,ls,ql,qr,x,id);
	if(qr>mid)insert(mid+1,r,rs,ql,qr,x,id);
}
void del(int l,int r,int p,int ql,int qr,int x,int id){
	if(r<ql||qr<l)return ;
	if(ql<=l&&r<=qr)
		return tr[p].erase({x,id}),void();
	if(ql<=mid)del(l,mid,ls,ql,qr,x,id);
	if(qr>mid)del(mid+1,r,rs,ql,qr,x,id);
}
int query(int l,int r,int p,int x){
	int mx=0;
	if(!tr[p].empty())mx=max(mx,tr[p].rbegin()->first);
	if(l==r)return mx;
	if(x<=mid)return max(mx,query(l,mid,ls,x));
	return max(mx,query(mid+1,r,rs,x));
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	build(1,1,n);
	for(int i=1;i<=n;i++)
		cin>>a[i],insert(1,n,1,i,i,a[i],0);
	int q;cin>>q;
	for(int i=1;i<=q;i++){
		int op,l,r,x;cin>>op;
		if(op==1)
			cin>>l>>r>>x,qu[i]={l,r,x},insert(1,n,1,l,r,x,i);
		else if(op==2)
			cin>>x,del(1,n,1,qu[x][0],qu[x][1],qu[x][2],x);
		else cin>>x,cout<<query(1,n,1,x)<<"\n";
	}
}