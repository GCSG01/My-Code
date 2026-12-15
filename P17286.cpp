#include<bits/stdc++.h>
#define int unsigned int
using namespace std;
const int N=2e5+5;
inline void rd(int &x){
	cin>>x;
	// char c=getchar();x=0;
	// while(c<'0'||c>'9')c=getchar();
	// while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();
}
inline void print(int x){
	cout<<x;
	// if(x>9)print(x/10);putchar(x%10+'0');
}
int n,m,bk,a[N];
int st[20][N],lg[N];
int lmn[N],rmn[N];
int f[N],g[N],sf[N],sg[N];
int stk[N],top;
struct node{
	int x,y,pre,nex;
}b[N];
int cnt,pre[N],nex[N];
inline int get_max(int l,int r){
	int k=lg[r-l+1],x=st[k][l],y=st[k][r-(1u<<k)+1];
	return a[x]>a[y]?x:y;
}
void build(){
	for(int i=1;i<=n;i++)st[0][i]=i;
	for(int i=1;i<=19;i++)
		for(int j=1;j+(1<<i)-1<=n;j++){
			int x=st[i-1][j],y=st[i-1][j+(1<<(i-1))];
			st[i][j]=a[x]>a[y]?x:y;
		}
	top=0;
	for(int i=1;i<=n;i++){
		while(top&&a[stk[top]]<=a[i])top--;
		lmn[i]=top?stk[top]:0,stk[++top]=i;
	}top=0;
	for(int i=n;i>=1;i--){
		while(top&&a[stk[top]]<=a[i])top--;
		rmn[i]=top?stk[top]:n+1,stk[++top]=i;
	}
	f[0]=0,g[n+1]=sf[0]=0,sg[n+1]=0;
	for(int i=1;i<=n;i++)
		f[i]=f[lmn[i]]+a[i]*(i-lmn[i]),sf[i]=sf[i-1]+f[i];
	for(int i=n;i>=1;i--)
		g[i]=g[rmn[i]]+a[i]*(rmn[i]-i),sg[i]=sg[i+1]+g[i];
}
inline int qry(int l,int r){
	if(l>r)return 0;
	int p=get_max(l,r);
	return a[p]*(p-l+1)*(r-p+1)
		+(sf[r]-sf[p])-f[p]*(r-p)
		+(sg[l]-sg[p])-g[p]*(p-l);
}
void insert(int x,int y){
	int l=1,r=cnt+1;
	while(l<r){
		int mid=(l+r)>>1;
		if(b[mid].x<x)l=mid+1;
		else r=mid;
	}
	int i=l;
	if(i<=cnt&&b[i].x==x)b[i].y+=y;
	else{
		cnt++;
		for(int j=cnt;j>i;j--)b[j]=b[j-1];
		b[i].x=x,b[i].y=a[x]+y;
	}
	l=1,r=x-1;
	while(l<=r){
		int mid=(l+r)>>1;
		if(a[get_max(mid,x-1)]>b[i].y)l=mid+1;
		else r=mid-1;
	}
	b[i].pre=r;
	l=x+1,r=n;
	while(l<=r){
		int mid=(l+r)>>1;
		if(a[get_max(x+1,mid)]>b[i].y)r=mid-1;
		else l=mid+1;
	}
	b[i].nex=l;
}
int query(int l,int r){
	int ans=qry(l,r),bl=1,br=cnt;
	while(bl<=br&&b[bl].x<l)bl++;
	while(bl<=br&&b[br].x>r)br--;
	if(bl>br)return ans;
	top=0;
	for(int i=bl;i<=br;i++){
		while(top&&b[stk[top]].y<=b[i].y)top--;
		pre[i]=top?b[stk[top]].x:0;
		stk[++top]=i;
	}
	top=0;
	for(int i=br;i>=bl;i--){
		while(top&&b[stk[top]].y<=b[i].y)top--;
		nex[i]=top?b[stk[top]].x:n+1;
		stk[++top]=i;
	}
	for(int i=bl;i<=br;i++){
		int x=b[i].x;
		int L=max({pre[i],b[i].pre,l-1});
		int R=min({nex[i],b[i].nex,r+1});
		ans-=qry(L+1,R-1);
		ans+=qry(L+1,x-1)+qry(x+1,R-1)+b[i].y*(x-L)*(R-x);
	}
	return ans;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	rd(n),rd(m),bk=sqrt(log2(n)*n);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
	build();
	int lst=0;
	while(m--){
		int op,x,y;rd(op),rd(x),rd(y);
		if(op==1){
			x^=lst,insert(x,y);
			if(cnt>bk){
				for(int i=1;i<=cnt;i++)
					a[b[i].x]=b[i].y;
				cnt=0,build();
			}
		}
		else x^=lst,y^=lst,print(lst=query(x,y)),puts("");
	}
}