#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int inf=1e9;
#ifdef __clang__
	constexpr int N=20;
#else
	constexpr int N=1e5+5;
#endif
int n,m,a[N];
vector<array<int,2>>g[N];
vector<array<int,2>>ev[N];
struct DSU{
	int fa[N];
	inline int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);};
	inline void init(){
		for(int i=1;i<=n;i++)fa[i]=i;
	}
	inline void merge(int x,int y){
		fa[find(x)]=find(y);
	}
}dsu;
namespace seg1{
	struct node{
		array<int,2>mn,se;
	}tr[N<<2];
	#define ls p<<1
	#define rs p<<1|1
	#define mid ((l+r)>>1)
	inline node merge(node A,node B){
		node c;
		vector<array<int,2>>tmp;
		tmp.push_back(A.mn),tmp.push_back(A.se),
		tmp.push_back(B.mn),tmp.push_back(B.se);
		sort(tmp.begin(),tmp.end());
		c.mn=tmp[0];
		c.se={inf,0};
		for(auto i:tmp)
			if(dsu.find(i[1])!=dsu.find(c.mn[1])){
				c.se=i;break;
			}
		return c;
	}
	inline void push_up(int p){
		tr[p]=merge(tr[ls],tr[rs]);
	}
	void build(int l,int r,int p){
		if(l==r)
			return tr[p]={{a[l],dsu.find(l)},{inf,0}},void();
		build(l,mid,ls),build(mid+1,r,rs),push_up(p);
	}
	node query(int l,int r,int p,int ql,int qr){
		if(ql<=l&&r<=qr)
			return tr[p];
		if(qr<=mid)return query(l,mid,ls,ql,qr);
		if(ql>mid)return query(mid+1,r,rs,ql,qr);
		return merge(query(l,mid,ls,ql,qr),query(mid+1,r,rs,ql,qr));
	}
};
multiset<array<int,3>>q[N];
namespace seg2{
	array<int,2>tr[N<<2];
	#define ls p<<1
	#define rs p<<1|1
	#define mid ((l+r)>>1)
	inline void push_up(int p){
		tr[p]=min(tr[ls],tr[rs]);
	}
	void build(int l,int r,int p){
		if(l==r)
			return tr[p]={inf,0},q[l].clear(),void();
		build(l,mid,ls),build(mid+1,r,rs),push_up(p);
	}
	void update(int l,int r,int p,int x,array<int,2>k){
		if(l==r){
			if(k[0]<0)q[l].erase({a[-k[0]],-k[0],k[1]});
			else q[l].insert({a[k[0]],k[0],k[1]});
			if(q[l].empty())tr[p]={inf,0};
			else tr[p]={(*q[l].begin())[0],(*q[l].begin())[1]};
			return ;
		}
		if(x<=mid)update(l,mid,ls,x,k);
		else update(mid+1,r,rs,x,k);
		push_up(p);
	}
	array<int,2>query(int l,int r,int p,int ql,int qr){
		if(ql>qr)return {inf,0};
		if(ql<=l&&r<=qr)return tr[p];
		if(qr<=mid)return query(l,mid,ls,ql,qr);
		if(ql>mid)return query(mid+1,r,rs,ql,qr);
		return min(query(l,mid,ls,ql,qr),query(mid+1,r,rs,ql,qr));
	}
}
array<int,2>out[N];
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1,x,l,r;i<=m;i++)
		cin>>x>>l>>r,ev[l].push_back({x,i}),ev[r+1].push_back({-x,i}),g[x].push_back({l,r});
	dsu.init();
	int sumedge=0,ans=0;
	while(sumedge<n-1){
		seg1::build(1,n,1),seg2::build(1,n,1);
		for(int i=1;i<=n;i++)out[i]={inf,0};
		for(int i=1;i<=n;i++)
			for(auto [l,r]:g[i]){
				int fi=dsu.find(i);
				auto res=seg1::query(1,n,1,l,r);
				if(res.mn[1]==fi)
					res.se[0]+=a[i],out[fi]=min(out[fi],res.se);
				else res.mn[0]+=a[i],out[fi]=min(out[fi],res.mn);
			}
		for(int i=1;i<=n;i++){
			int fi=dsu.find(i);
			for(auto j:ev[i])
				seg2::update(1,n,1,dsu.find(abs(j[0])),j);
			auto res=min(seg2::query(1,n,1,1,fi-1),seg2::query(1,n,1,fi+1,n));
			out[fi]=min(out[fi],{res[0]+a[i],res[1]});
		}
		vector<array<int,3>>ed;
		for(int i=1;i<=n;i++)
			if(dsu.find(i)==i)ed.push_back({i,out[i][1],out[i][0]});
		sort(ed.begin(),ed.end());
		for(auto [u,v,w]:ed){
			if(!u||!v)continue;
			u=dsu.find(u),v=dsu.find(v);
			if(u==v)continue;
			dsu.merge(u,v),sumedge++,ans+=w;
		}
	}
	cout<<ans;
}
