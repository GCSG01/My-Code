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
vector<array<int,2>>g[N],ev[N];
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
multiset<pair<int,int>>q[N];
namespace seg2{
	int tr[N<<2];
	#define ls p<<1
	#define rs p<<1|1
	#define mid ((l+r)>>1)
	inline void push_up(int p){
		tr[p]=min(tr[ls],tr[rs]);
	}
	void build(int l,int r,int p){
		if(l==r)
			return tr[p]=inf,q[l].clear(),void();
		build(l,mid,ls),build(mid+1,r,rs);
	}
	void update(int l,int r,int p,int x,array<int,2>k){
		if(l==r){
			if(k[0]<0)q[l].erase({k[0],k[1]});
			else q[l].insert({k[0],k[1]});
			tr[p]=q[l].begin()->second;
			return ;
		}
		if(x<=mid)update(l,mid,ls,x,k);
		else update(mid+1,r,rs,x,k);
		push_up(p);
	}
	int query(int l,int r,int p,int ql,int qr){
		if(ql<=l&&r<=qr)return tr[p];
		int res=inf;
		if(ql<=mid)res=min(res,query(l,mid,ls,ql,qr));
		if(qr>mid)res=min(res,query(mid+1,r,rs,ql,qr));
		return res;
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
	int sumedge=0;
	while(sumedge<n-1){
		seg1::build(1,n,1),seg2::build(1,n,1);
		for(int i=1;i<=n;i++)out[i]={inf,0};
		for(int i=1;i<=n;i++)
			for(auto [l,r]:g[i]){
				int fi=dsu.find(i);
				auto res=seg1::query(1,n,1,l,r);
				if(res.mn[1]==fi)
					out[i]=min(out[i],res.se);
				else out[i]=min(out[i],res.mn);
			}
		vector<array<int,2>>ed;
		for(int i=1;i<=n;i++)
			if(dsu.find(i)==i)ed.push_back({i,out[i][0]});
		for(int i=1;i<=n;i++){
			for(auto j:ev[i])
				seg2::update(1,n,1,dsu.find(abs(j[0])),j);
			int fi=dsu.find(i);
			ed.push_back({i,min(seg2::query(1,n,1,1,fi-1),seg2::query(1,n,1,fi+1,n))});
		}
		sort(ed.begin(),ed.end());
		for(auto [u,v]:ed){
			u=dsu.find(u),v=dsu.find(v);
			if(u==v)continue;
			dsu.merge(u,v),sumedge++;
		}
	}
}