#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5,inf=-1e18;
int n,m,a[N];
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
struct mat{
	int a,b;
	inline mat(){}
	inline mat(const mat &p)=default;
	inline mat(int _a,int _b):a(_a),b(_b){}
	inline mat operator+(const mat &B)const{
		return {max(a,B.a),max(b,B.b)};
	}
	inline mat operator*(const mat &B)const{
		return{
			a==inf||B.a==inf?inf:a+B.a,
			b==inf||B.a==inf?B.b:max(b+B.a,B.b)
		};
	}
	inline bool operator!=(const mat &p)const{
		return a!=p.a||b!=p.b;
	}
}I(0,inf);
struct node{
	int sum,cnt;
	mat mx,se,tmx,tse;
}tr[N<<2];
inline node operator+(const node &A,const node &B){
	node C;
	C.sum=A.sum+B.sum;
	if(A.mx.a>B.mx.a){
		C.mx=A.mx,C.cnt=A.cnt;
		C.se=A.se+B.se+B.mx;
		return C;
	}
	if(A.mx.a<B.mx.a){
		C.mx=B.mx,C.cnt=B.cnt;
		C.se=A.se+B.se+A.mx;
		return C;
	}
	C.cnt=A.cnt+B.cnt;
	C.mx=A.mx+B.mx;
	C.se=A.se+B.se;
	return C;
}
inline void push_up(int p){
	node tmp=tr[ls]+tr[rs];tmp.tmx=tr[p].tmx,tmp.tse=tr[p].tse;
	tr[p]=tmp;
}
inline void updmx(int p,mat v){//修改 mx
	tr[p].mx=v*tr[p].mx;
	tr[p].tmx=v*tr[p].tmx;
	tr[p].sum+=tr[p].cnt*v.a;
}
inline void updse(int p,mat v,int len){//修改 se
	tr[p].se=v*tr[p].se;
	tr[p].tse=v*tr[p].tse;
	tr[p].sum+=(len-tr[p].cnt)*v.a;
}
inline void push_down(int l,int r,int p){
	mat tmx=tr[p].tmx,tse=tr[p].tse;
	int oldmax=tr[p].mx.a-tmx.a;
	updmx(ls,tr[ls].mx.a==oldmax?tmx:tse);
	updse(ls,tse,mid-l+1);
	updmx(rs,tr[rs].mx.a==oldmax?tmx:tse);
	updse(rs,tse,r-mid);
	tr[p].tmx=tr[p].tse=I;
}
void build(int l,int r,int p){
	tr[p].tmx=tr[p].tse=I;
	if(l==r)
		return tr[p]={0,1,{0,0},{inf,inf},I,I},void();
	build(l,mid,ls),build(mid+1,r,rs),push_up(p);
}
void update(int l,int r,int p,int ql,int qr,int k){
	if(ql<=l&&r<=qr)
		return updmx(p,{k,k}),updse(p,{k,k},r-l+1),void();
	push_down(l,r,p);
	if(ql<=mid)update(l,mid,ls,ql,qr,k);
	if(qr>mid)update(mid+1,r,rs,ql,qr,k);
	push_up(p);
}
void chmin(int l,int r,int p,int ql,int qr,int k){
	if(k>=tr[p].mx.a)return ;
	if(ql<=l&&r<=qr&&k>tr[p].se.a)
		return updmx(p,{k-tr[p].mx.a,k-tr[p].mx.a});
	if(l>=r)return ;
	push_down(l,r,p);
	if(ql<=mid)chmin(l,mid,ls,ql,qr,k);
	if(qr>mid)chmin(mid+1,r,rs,ql,qr,k);
	push_up(p);
}
node query(int l,int r,int p,int ql,int qr){
	if(ql<=l&&r<=qr)
		return tr[p];
	push_down(l,r,p);
	if(qr<=mid)return query(l,mid,ls,ql,qr);
	if(ql>mid)return query(mid+1,r,rs,ql,qr);
	return query(l,mid,ls,ql,qr)+query(mid+1,r,rs,ql,qr);
}
vector<array<int,2>>q[N];
int Ans[N];
unordered_map<int,int>t;
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n,build(1,n,1);
	for(int i=1;i<=n;i++)cin>>a[i];
	cin>>m;
	for(int i=1,l,r;i<=m;i++)
		cin>>l>>r,q[r].push_back({l,i});
	for(int i=1;i<=n;i++){
		update(1,n,1,t[a[i]]+1,i,a[i]),t[a[i]]=i;
		for(auto [y,id]:q[i]){
			auto res=query(1,n,1,y,i);
			Ans[id]=max(res.mx.b,res.se.b);
		}
	}
	for(int i=1;i<=m;i++)cout<<Ans[i]<<"\n";
}