
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,op[N],a[N],b[N],x[N],tot,m;
int tr[N<<2],tag[N<<2];
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
inline void upd(int p,int l,int r,int k){
	int len=x[r+1]-x[l];
	if(k==0)tr[p]=0,tag[p]=0;
	else if(k==1)tr[p]=len,tag[p]=1;
	else{
		tr[p]=len-tr[p];
		if(tag[p]==-1)tag[p]=2;
		else if(tag[p]==2)tag[p]=-1;
		else tag[p]^=1;
	}
}
inline void push_down(int p,int l,int r){
	if(l==r||tag[p]==-1)return;
	upd(ls,l,mid,tag[p]),upd(rs,mid+1,r,tag[p]),tag[p]=-1;
}
void update(int p,int l,int r,int ql,int qr,int k){
	if(ql<=l&&r<=qr)return upd(p,l,r,k);
	push_down(p,l,r);
	if(ql<=mid)update(ls,l,mid,ql,qr,k);
	if(qr>mid)update(rs,mid+1,r,ql,qr,k);
	tr[p]=tr[ls]+tr[rs];
}
int query(int p,int l,int r){
	int len=x[r+1]-x[l];
	if(!tr[p])return x[l];
	if(tr[p]==len)return x[r+1];
	push_down(p,l,r);
	if(tr[ls]<x[mid+1]-x[l])return query(ls,l,mid);
	return query(rs,mid+1,r);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	tot=1,x[1]=1;
	for(int i=1;i<=n;i++)
		cin>>op[i]>>a[i]>>b[i],x[++tot]=a[i],x[++tot]=b[i]+1;
	sort(x+1,x+tot+1);
	tot=unique(x+1,x+tot+1)-x-1;
	m=tot-1;
	fill(tag,tag+(N<<2),-1);
	for(int i=1;i<=n;i++){
		int l=lower_bound(x+1,x+tot+1,a[i])-x;
		int r=lower_bound(x+1,x+tot+1,b[i]+1)-x-1;
		update(1,1,m,l,r,op[i]==1?1:op[i]==2?0:2);
		cout<<query(1,1,m)<<"\n";
	}
}