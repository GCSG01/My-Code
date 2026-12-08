#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5,M=5e5+5,B=1.1e3+5,V=1e5+5,inf=1e9;
int n,m,bk,a[N];
int qtot,Ans[N];
int id[N],ll[B],rr[B];
array<int,4>quer[M];
int pos[V];//x 第一次出现的位置
int num[N];//a_i
int siz[V];//x 出现次数
int fa[N];
int mx,tag;
inline void insert(int i,int x){
	if(!pos[x])
		pos[x]=i,num[i]=x,siz[x]=1,fa[i]=i;
	else fa[i]=pos[x],siz[x]++;
}
inline int find(int x){
	while(fa[x]!=x)
		fa[x]=fa[fa[x]],x=fa[x];
	return x;
}
inline void merge(int x,int y){
	if(!pos[y])
		num[pos[y]=pos[x]]=y,siz[y]=siz[x],pos[x]=siz[x]=0;
	else fa[pos[x]]=pos[y],siz[y]+=siz[x],pos[x]=siz[x]=0;
}
inline void build(int i){
	int l=ll[i],r=rr[i];
	mx=-inf,tag=0;
	for(int i=l;i<=r;i++)
		mx=max(mx,a[i]),insert(i,a[i]);
}
inline void cover(int x){
	if(!x||x>=mx-tag)return;
	if(x>(mx-tag)/2){
		for(int i=x+tag+1;i<=mx;i++)
			if(pos[i])merge(i,i-x);
		mx=min(mx,x+tag);
	}
	else{
		for(int i=x+tag;i>=tag;i--)
			if(pos[i])merge(i,i+x);
		tag+=x;
	}
}
inline void update(int i,int ql,int qr,int x){
	if(!x||x>=mx-tag)return;
	int l=ll[i],r=rr[i];
	for(int i=l;i<=r;i++){
		int v=num[find(i)];
		if(pos[v])
			pos[v]=siz[v]=0;
		a[i]=v-tag;
	}
	for(int i=ql;i<=qr;i++)
		if(a[i]>x)a[i]-=x;
	build(i);
}
inline int query(int i,int ql,int qr,int x){
	int sum=0;
	for(int j=ql;j<=qr;j++)
		sum+=(num[find(j)]==x+tag);
	return sum;
}
inline void rd(int &x){
	char c=getchar_unlocked();x=0;
	while(c>'9'||c<'0')c=getchar_unlocked();
	while(c>='0'&&c<='9')
		x=x*10+c-'0',c=getchar_unlocked();
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	rd(n),rd(m),bk=sqrt(n);
	for(int i=1;i<=n;i++)rd(a[i]),id[i]=(i-1)/bk+1;
	for(int i=1;i<=n;i++)rr[id[i]]=i;
	for(int i=n;i>=1;i--)ll[id[i]]=i;
	for(int i=1,op,l,r,x;i<=m;i++)
		rd(op),rd(l),rd(r),rd(x),quer[i]={op,l,r,x};
	for(int i=1;i<=id[n];i++){
		int L=ll[i],R=rr[i];
		mx=tag=0;
		memset(siz,0,sizeof siz);
		build(i),qtot=0;
		for(int j=1;j<=m;j++){
			auto [op,l,r,x]=quer[j];
			l=max(l,L),r=min(r,R);
			if(op==2)qtot++;
			if(l>r)continue;
			if(op==1){
				if(l==L&&R==r)cover(x);
				else update(i,l,r,x);
			}
			else{
				if(x+tag>V)continue;
				if(l==L&&R==r)Ans[qtot]+=siz[x+tag];
				else Ans[qtot]+=query(i,l,r,x);
			}
		}
	}
	for(int i=1;i<=qtot;i++)cout<<Ans[i]<<"\n";
}