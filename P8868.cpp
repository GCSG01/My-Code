#include<bits/stdc++.h>
using namespace std;
#define ull unsigned long long
const int N=3e5+5;
int n,m;
struct node{
	ull ta,tb;
	ull s,sa,sb;
	ull cnt,h,ha,hb;
	ull ans,len;
}tr[N*4];
ull ans[N],a[N],b[N];
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
inline void push_up(int p){
	tr[p].s=tr[ls].s+tr[rs].s,
	tr[p].sa=tr[ls].sa+tr[rs].sa,
	tr[p].sb=tr[ls].sb+tr[rs].sb,
	tr[p].ans=tr[ls].ans+tr[rs].ans;
}
inline void upd(int p,node v){
	auto &u=tr[p];
	u.ans+=u.s*v.cnt+u.sa*v.hb+u.sb*v.ha+v.h*u.len,
	u.h+=u.ta*u.tb*v.cnt+u.ta*v.hb+u.tb*v.ha+v.h,
	u.ha+=u.ta*v.cnt+v.ha,
	u.hb+=u.tb*v.cnt+v.hb,
	u.s+=u.sa*v.tb+u.sb*v.ta+v.tb*v.ta*u.len,
	u.sa+=v.ta*u.len,
	u.sb+=v.tb*u.len,
	u.cnt+=v.cnt,u.ta+=v.ta,u.tb+=v.tb;
}
inline void push_down(int p){
	upd(ls,tr[p]),upd(rs,tr[p]);
	tr[p].h=tr[p].ha=tr[p].hb=tr[p].cnt=tr[p].ta=tr[p].tb=0;
}
void build(int l,int r,int p){
	tr[p].len=r-l+1;
	if(l==r)return ;
	build(l,mid,ls),build(mid+1,r,rs);
}
void update(int l,int r,int p,int ql,int qr,ull x,int op){
	if(ql>qr)return ;
	if(ql<=l&&r<=qr){
		if(!op)upd(p,{x,0,0,0,0,0,0,0,0,0,r-l+1ull});
		else upd(p,{0,x,0,0,0,0,0,0,0,0,r-l+1ull});
		return ;
	}
	push_down(p);
	if(ql<=mid)update(l,mid,ls,ql,qr,x,op);
	if(qr>mid)update(mid+1,r,rs,ql,qr,x,op);
	push_up(p);
}
ull query(int l,int r,int p,int ql,int qr){
	if(ql<=l&&r<=qr)return tr[p].ans;
	push_down(p);
	ull res=0;
	if(ql<=mid)res+=query(l,mid,ls,ql,qr);
	if(qr>mid)res+=query(mid+1,r,rs,ql,qr);
	return res;
}
vector<array<int,2>>t[N];
int st1[N],st2[N];
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int T;cin>>T>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=n;i++)cin>>b[i];
	cin>>m;
	for(int i=1,l,r;i<=m;i++)
		cin>>l>>r,t[r].push_back({l,i});
	build(1,n,1),a[0]=n+1,b[0]=n+1;
	int tp1=1,tp2=1;
	for(int i=1;i<=n;i++){
		while(a[st1[tp1]]<a[i])
			update(1,n,1,st1[tp1-1]+1,st1[tp1],-a[st1[tp1]],0),tp1--;
		while(b[st2[tp2]]<b[i])
			update(1,n,1,st2[tp2-1]+1,st2[tp2],-b[st2[tp2]],1),tp2--;
		update(1,n,1,st1[tp1]+1,i,a[i],0);
		update(1,n,1,st2[tp2]+1,i,b[i],1);
		st1[++tp1]=i,st2[++tp2]=i;
		upd(1,{0,0,0,0,0,1,0,0,0,0,0});
		for(auto j:t[i])
			ans[j[1]]=query(1,n,1,j[0],i);
	}
	for(int i=1;i<=m;i++)cout<<ans[i]<<"\n";
}