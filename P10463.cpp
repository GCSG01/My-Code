#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5;
int gcd(int a,int b){
	return (!a||!b)?a+b:gcd(b,a%b);
}
int n,m,a[N];
struct BIT{
	int tr[N];
	inline int lowbit(int x){return x&-x;}
	inline void add(int x,int k){
		while(x<=n)tr[x]+=k,x+=lowbit(x);
	}
	inline void update(int l,int r,int k){
		add(l,k),add(r+1,-k);
	}
	inline int query(int x,int s=0){
		while(x)s+=tr[x],x-=lowbit(x);
		return s;
	}
}bit;
int tr[N<<2];
#define ls (p<<1)
#define rs (p<<1|1)
#define mid ((l+r)>>1)
inline void push_up(int p){
	tr[p]=gcd(tr[ls],tr[rs]);
}
void build(int l,int r,int p){
	if(l==r)
		return tr[p]=a[l]-a[l-1],void();
	build(l,mid,ls),build(mid+1,r,rs),push_up(p);
}
void update(int l,int r,int p,int x,int k){
	if(x>n)return ;
	if(l==r)
		return tr[p]+=k,void();
	if(x<=mid)update(l,mid,ls,x,k);
	else update(mid+1,r,rs,x,k);
	push_up(p);
}
int query(int l,int r,int p,int ql,int qr){
	if(ql>qr)return 0;
	if(ql<=l&&r<=qr)return tr[p];
	if(qr<=mid)return query(l,mid,ls,ql,qr);
	if(ql>mid)return query(mid+1,r,rs,ql,qr);
	return gcd(query(l,mid,ls,ql,qr),query(mid+1,r,rs,ql,qr));
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	build(1,n,1);
	while(m--){
		char op;
		int l,r,k;cin>>op>>l>>r;
		if(op=='C')
			cin>>k,update(1,n,1,l,k),update(1,n,1,r+1,-k),bit.update(l,r,k);
		else cout<<abs(gcd(query(1,n,1,l+1,r),a[l]+bit.query(l)))<<"\n";
	}
}