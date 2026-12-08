#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
struct node{
	int l,r,t,id;
}qu[N];
struct change{
	int x,y,t;
}ch[N];
int n,m,kc,nq,nc;
int a[N],t[N];
int ans,Ans[N];
int pos[N];
void add(int x){
	if(!(t[x]++))ans++;
}
void del(int x){
	if(!(--t[x]))ans--;
}
void update(change &upd,int x){
	if(qu[x].l<=upd.x&&upd.x<=qu[x].r)
		del(a[upd.x]),add(upd.y);
	swap(a[upd.x],upd.y);
}
void rd(int &x){
	char c=getchar_unlocked();x=0;
	while(c<'0'||c>'9')c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	rd(n),rd(m),kc=pow(n,35.00/48.00);
	for(int i=1;i<=n;i++)rd(a[i]),pos[i]=i/kc;
	for(int i=1;i<=m;i++){
		char op=getchar_unlocked();
		while(op!='Q'&&op!='R')op=getchar_unlocked();
		int A,B;rd(A),rd(B);
		if(op=='Q')nq++,qu[nq]={A,B,nc,nq};
		else nc++,ch[nc]={A,B,nc};
	}
	sort(qu+1,qu+nq+1,[](auto A,auto B){
		return pos[A.l]!=pos[B.l]?A.l<B.l:(pos[A.r]==pos[B.r]?A.t<B.t:A.r<B.r);
	});
	int l=1,r=0,t=0;
	for(int i=1;i<=nq;i++){
		node now=qu[i];
		while(l>now.l)add(a[--l]);
		while(l<now.l)del(a[l++]);
		while(r<now.r)add(a[++r]);
		while(r>now.r)del(a[r--]);
		while(t<now.t)update(ch[++t],i);
		while(t>now.t)update(ch[t--],i);
		Ans[now.id]=ans;
	}
	for(int i=1;i<=nq;i++)cout<<Ans[i]<<"\n";
}