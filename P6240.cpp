#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=4e4+5,M=2e5+5;
int n,m,h[N],w[N];
int pre[M],suf[M];
int f[N][205];
int Ans[M];
struct node{
	int l,r,v;
}qu[M];
void solve(int l,int r,int ql,int qr){
	if(ql>qr)return ;
	int qtot=ql-1,mid=(l+r)>>1;
	memset(f[mid],0,sizeof f[mid]);
	memset(f[mid+1],0,sizeof f[mid+1]);
	for(int i=h[mid];i<=200;i++)f[mid][i]=w[mid];
	for(int i=h[mid+1];i<=200;i++)f[mid+1][i]=w[mid+1];
	for(int i=mid-1;i>=l;i--){
		for(int j=0;j<h[i];j++)
			f[i][j]=f[i+1][j];
		for(int j=200;j>=h[i];j--)
			f[i][j]=max(f[i+1][j],f[i+1][j-h[i]]+w[i]);
	}
	for(int i=mid+2;i<=r;i++){
		for(int j=0;j<h[i];j++)
			f[i][j]=f[i-1][j];
		for(int j=200;j>=h[i];j--)
			f[i][j]=max(f[i-1][j],f[i-1][j-h[i]]+w[i]);
	}
	int tot=0;
	for(int i=ql;i<=qr;i++){
		int x=pre[i];
		if(qu[x].r<=mid)pre[++qtot]=x;
		else if(qu[x].l>mid)suf[++tot]=x;
		else for(int j=0;j<=qu[x].v;j++)
			Ans[x]=max(Ans[x],f[qu[x].l][j]+f[qu[x].r][qu[x].v-j]);
	}
	for(int i=1;i<=tot;i++)
		pre[qtot+i]=suf[i];
	solve(l,mid,ql,qtot),solve(mid+1,r,qtot+1,qtot+tot);
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>h[i];
	for(int i=1;i<=n;i++)cin>>w[i];
	int tot=0;
	for(int i=1,x,y,z;i<=m;i++){
		cin>>x>>y>>z;
		qu[i]={x,y,z};
		if(x==y)
			Ans[i]=(z>=h[x]?w[x]:0);
		else pre[++tot]=i;
	}
	solve(1,n,1,tot);
	for(int i=1;i<=m;i++)cout<<Ans[i]<<"\n";
}