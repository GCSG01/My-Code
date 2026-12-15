#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5;
int n,q,a[N];
int st[21][N],lg[N];
int lmn[N],rmn[N];
int fl[N],fr[N];
int f[N],sf[N],g[N],sg[N];
inline void rd(int &x){
	char c=getchar();x=0;
	bool f=0;
	while(c<'0'||c>'9')f|=c=='-',c=getchar();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();
	f?x=-x:0;
}
inline void print(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)print(x/10);putchar(x%10+'0');
}
inline int chmin(int x,int y){
	return a[x]<a[y]?x:y;
}
void build(){
	for(int i=1;i<=n;i++)st[0][i]=i;
	for(int i=1;i<=19;i++)
		for(int j=1;j+(1<<i)-1<=n;j++)
			st[i][j]=chmin(st[i-1][j],st[i-1][j+(1<<(i-1))]);
	vector<int>stk;
	for(int i=1;i<=n;i++){
		while(!stk.empty()&&a[stk.back()]>=a[i])stk.pop_back();
		lmn[i]=stk.empty()?0:stk.back(),stk.push_back(i);
	}stk.clear();
	for(int i=n;i>=1;i--){
		while(!stk.empty()&&a[stk.back()]>=a[i])stk.pop_back();
		rmn[i]=stk.empty()?n+1:stk.back(),stk.push_back(i);
	}
	f[0]=sf[0]=g[n+1]=sg[n+1]=0;
	for(int i=1;i<=n;i++)
		f[i]=f[lmn[i]]+a[i]*(i-lmn[i]),sf[i]=sf[i-1]+f[i];
	for(int i=n;i>=1;i--)
		g[i]=g[rmn[i]]+a[i]*(rmn[i]-i),sg[i]=sg[i+1]+g[i];
}
int get_min(int l,int r){
	int k=lg[r-l+1];
	return chmin(st[k][l],st[k][r-(1<<k)+1]);
}
int query(int l,int r){
	int pos=get_min(l,r);
	return a[pos]*(pos-l+1)*(r-pos+1)
		+(sf[r]-sf[pos])-f[pos]*(r-pos)
		+(sg[l]-sg[pos])-g[pos]*(pos-l);
}
signed main(){
	rd(n),rd(q);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
	build();
	while(q--){
		int l,r;rd(l),rd(r),print(query(l,r)),puts("");
	}
}