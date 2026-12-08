#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int n,m;
int ansnow[N];
int a[N],lst[N];
int tr[N];
struct node{
	int l,r,id;
}q[N];
inline int lowbit(int x){return x&-x;}
inline void update(int x,int v){
	while(x<=n)tr[x]+=v,x+=lowbit(x);
}
inline int query(int x,int s=0){
	while(x)s+=tr[x],x-=lowbit(x);
	return s;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	cin>>m;
	for(int i=1;i<=m;i++)
		cin>>q[i].l>>q[i].r,q[i].id=i;
	sort(q+1,q+m+1,[](node a,node b){return a.r<b.r;});
	int now=1;
	for(int i=1;i<=m;i++){
		int l=q[i].l,r=q[i].r;
		while(now<=r){
			if(lst[a[now]])update(lst[a[now]],-1);
			update(now,1),lst[a[now]]=now,now++;
		}
		ansnow[q[i].id]=query(r)-query(l-1);
	}
	for(int i=1;i<=m;i++)cout<<ansnow[i]<<"\n";
}