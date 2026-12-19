#include<bits/stdc++.h>
#define int long long
using namespace std;
#ifdef __clang__
const int N=50;
#else
const int N=1e5+5;
#endif
int n,k,a[N];
int pre[N][18];
int nor(int l,int r){
	int ans=0;
	for(int i=0;i<k;i++){
		if(pre[r][i]<l&&l%2!=r%2)ans|=1<<i;
		if(pre[r][i]==l&&l%2==r%2)ans|=1<<i;
		if(pre[r][i]>l&&pre[r][i]%2!=r%2)ans|=1<<i;
	}
	return ans;
}
int tr[N<<2];
int tag[N<<2];
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
inline void push_up(int p){
	tr[p]=max(tr[ls],tr[rs]);
}
void upd(int p,int x){
	tr[p]=max(tr[p],x),tag[p]=max(tag[p],x);
}
void build(int l,int r,int p){
	tr[p]=tag[p]=0;
	if(l==r)
		return tr[p]=a[l],void();
	build(l,mid,ls),build(mid+1,r,rs),push_up(p);
}
void push_down(int p){
	if(!tag[p])return ;
	upd(ls,tag[p]),upd(rs,tag[p]),tag[p]=0;
}
void update(int l,int r,int p,int ql,int qr,int x){
	if(ql>qr)return ;
	if(ql<=l&&r<=qr)
		return upd(p,x);
	push_down(p);
	if(ql<=mid)update(l,mid,ls,ql,qr,x);
	if(qr>mid)update(mid+1,r,rs,ql,qr,x);
	push_up(p);
}
void print(int l,int r,int p){
	if(l==r)return cout<<tr[p]<<" ",void();
	push_down(p),print(l,mid,ls),print(mid+1,r,rs);
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++)cin>>a[i];
	build(1,n,1);
	for(int i=1;i<=n;i++)
		for(int j=0;j<k;j++)
			if((a[i]>>j)&1)pre[i][j]=i;
			else pre[i][j]=pre[i-1][j];
	for(int i=1;i<=n;i++){
		for(int j=0;j<k;j++)
			for(int p=-2;p<=2;p++)
				if(pre[i][j]+p>=1&&pre[i][j]+p<=n)
					update(1,n,1,pre[i][j]+p,i,nor(pre[i][j]+p,i));
		update(1,n,1,1,i,nor(1,i));
	}
	print(1,n,1),cout<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int T;cin>>T;
	while(T--)solve();
}