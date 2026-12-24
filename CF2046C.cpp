#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
array<int,2>a[N];
int n,m,b[N],cnt[N],pre[N];
struct node{
	int sum,all;
}tr[N<<2];
#define ls (p<<1)
#define rs (p<<1|1)
#define mid ((l+r)>>1)
void build(int l,int r,int p){
	if(l==r)return tr[p].all=cnt[l],void();
	build(l,mid,ls),build(mid+1,r,rs);
	tr[p].all=tr[ls].all+tr[rs].all;
}
void update(int l,int r,int p,int x){
	tr[p].sum++;
	if(l==r)return;
	if(x<=mid)update(l,mid,ls,x);
	else update(mid+1,r,rs,x);
}
int query(int l,int r,int p,int x){
	if(!x)return 0;
	if(r<=x)return tr[p].sum;
	if(l>x)return 0;
	return query(l,mid,ls,x)+query(mid+1,r,rs,x);
}
int kth(int l,int r,int p,int k,int op){
	if(l==r)return l;
	int s=op?tr[ls].all-tr[ls].sum:tr[ls].sum;
	if(k<=s)return kth(l,mid,ls,k,op);
	return kth(mid+1,r,rs,k-s,op);
}
#undef ls
#undef rs
#undef mid
inline bool check(int v,int &x0,int &y0){
	for(int i=1;i<=m*4;i++)tr[i].sum=0;
	int c=0;
	for(int i=1;i<=n;){
		int j=i;
		while(j<=n&&a[j][0]==a[i][0])j++;
		for(int k=i;k<j;k++)update(1,m,1,a[k][1]),c++;
		if(c>=v&&n-c>=v){
			int z=max(kth(1,m,1,v,0),kth(1,m,1,v,1));
			int u=query(1,m,1,z);
			if(c-u>=v&&n-c-pre[z]+u>=v)
				return x0=a[i][0]+1,y0=b[z]+1,1;
		}
		i=j;
	}
	return 0;
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>a[i][0]>>a[i][1],b[i]=a[i][1];
	sort(a+1,a+n+1,[](auto a,auto b){return a[0]<b[0];});
	sort(b+1,b+n+1);
	m=unique(b+1,b+n+1)-b-1;
	for(int i=1;i<=m;i++)cnt[i]=pre[i]=0;
	for(int i=1;i<=n;i++)
		a[i][1]=lower_bound(b+1,b+m+1,a[i][1])-b;
	for(int i=1;i<=n;i++)cnt[a[i][1]]++;
	for(int i=1;i<=m;i++)pre[i]=pre[i-1]+cnt[i];
	for(int i=1;i<=m*4;i++)tr[i].all=0;
	build(1,m,1);
	int l=1,r=n/4,ans=0,ansx=0,ansy=0;
	while(l<=r){
		int mid=(l+r)>>1,x,y;
		if(check(mid,x,y))
			ans=mid,ansx=x,ansy=y,l=mid+1;
		else r=mid-1;
	}
	cout<<ans<<"\n"<<ansx<<" "<<ansy<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;cin>>T;
	while(T--)solve();
}