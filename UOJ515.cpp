#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5,inf=1e9;
int n,q;
vector<array<int,3>>ev[N];
vector<int>qry[N];
struct node{
	int a,b;
	inline node operator+(const node &B)const{
		if(a>B.a)return {a,max(b,B.a)};
		if(a<B.a)return {B.a,max(B.b,a)};
		return {a,max(b,B.b)};
	}
}tr[N<<2];
int tag[N<<2];
int Ans[N];
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
inline void push_down(int p){
	if(!tag[p])return ;
	if(tr[ls].a>tr[p].a)
		tr[ls].a=tr[p].a,tag[ls]+=tag[p];
	if(tr[rs].a>tr[p].a)
		tr[rs].a=tr[p].a,tag[rs]+=tag[p];
	tag[p]=0;
}
void build(int l,int r,int p){
	tr[p]={inf,0};
	if(l==r)return ;
	build(l,mid,ls),build(mid+1,r,rs);
}
void update(int l,int r,int p,int ql,int qr,int k){
	if(tr[p].a<=k)return ;
	if(ql<=l&&r<=qr&&tr[p].b<k)
		return tag[p]++,tr[p].a=k,void();
	push_down(p);
	if(ql<=mid)update(l,mid,ls,ql,qr,k);
	if(qr>mid)update(mid+1,r,rs,ql,qr,k);
	tr[p]=tr[ls]+tr[rs];
}
int query(int l,int r,int p,int x){
	if(l==r)return tag[p];
	push_down(p);
	if(x<=mid)return query(l,mid,ls,x);
	return query(mid+1,r,rs,x);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>q;
	for(int i=1,x;i<=n;i++)
		cin>>x,ev[i].push_back({x,0,q});
	for(int i=1;i<=q;i++){
		int op,x,y;cin>>op,Ans[i]=-1;
		if(op==1)
			cin>>x>>y,ev[x].back()[2]=i-1,ev[x].push_back({y,i,q});
		else if(op==2)
			cin>>x,qry[x].push_back(i);
	}
	build(0,q,1);
	for(int i=n;i;i--){
		for(auto j:ev[i])update(0,q,1,j[1],j[2],j[0]);
		for(auto j:qry[i])Ans[j]=query(0,q,1,j);
	}
	for(int i=1;i<=q;i++)
		if(Ans[i]!=-1)
			cout<<Ans[i]<<"\n";
}