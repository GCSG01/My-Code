#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5,M=1e6+5,B=3e2+5;
int n,m;
int a[N],t[400][N];
int Ans[M],f[400][400][400],tot;
struct node{
	int x,a,b,type,id,mm;
}q[4*M];
int pos[M],ll[M],rr[M];
int pre[M],que[M];
void add(int x,int v){
	for(int i=pos[x]+1;i<=pos[N-5];i++)pre[i]+=v;
	for(int i=x;i<=rr[pos[x]];i++)que[i]+=v;
}
int query(int x){
	if(x<=0)return 0;
	return pre[pos[x]]+que[x];
}
inline void rd(int &x){
	char c=getchar();x=0;
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();
}
inline void print(int x){
	if(x>9)print(x/10);putchar(x%10+'0');
}
signed main(){
	rd(n),rd(m);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=1;i<=n;i++)
		pos[i]=(i-1)/B+1,rr[pos[i]]=i;
	for(int i=n;i>=1;i--)ll[pos[i]]=i;
	for(int i=1;i<=B;i++){
		for(int j=1;j<=n;j++)
			t[i][j]=a[j]%i,f[i][pos[j]][t[i][j]]++;
		for(int j=1;j<=pos[n];j++)
			for(int k=1;k<=i;k++)
				f[i][j][k]+=f[i][j][k-1];
	}
	for(int i=1;i<=m;i++){
		int l,r,x,y,mod;rd(l),rd(r),rd(x),rd(y),rd(mod);
		x%=mod,y%=mod;
		if(x==y){
			Ans[i]=0;continue;
		}
		auto md=[&](int x){return x>=mod?x-mod:x;};
		if(mod<=B){
			if(pos[l]==pos[r]){
				for(int j=l;j<=r;j++)
					if(md(t[mod][j]+x)<md(t[mod][j]+y))Ans[i]++;
			}
			else{
				for(int j=l;j<=rr[pos[l]];j++)
					if(md(t[mod][j]+x)<md(t[mod][j]+y))Ans[i]++;
				for(int j=ll[pos[r]];j<=r;j++)
					if(md(t[mod][j]+x)<md(t[mod][j]+y))Ans[i]++;
				if(x<y){
					int b1=mod-y-1,a2=mod-x,b2=mod-1;
					for(int j=pos[l]+1;j<=pos[r]-1;j++)
						Ans[i]+=f[mod][j][b1]+f[mod][j][b2]-f[mod][j][a2-1];
				}
				else{
					int a=mod-x,b=mod-y-1;
					for(int j=pos[l]+1;j<=pos[r]-1;j++)
						Ans[i]+=f[mod][j][b]-f[mod][j][a-1];
				}
			}
		}
		else{
			if(x<y){
				int a1=0,b1=mod-y-1,a2=mod-x,b2=mod-1;
				q[++tot]={r,a1,b1,1,i,mod};
				q[++tot]={l-1,a1,b1,-1,i,mod};
				q[++tot]={r,a2,b2,1,i,mod};
				q[++tot]={l-1,a2,b2,-1,i,mod};
			}
			else{
				int a=mod-x,b=mod-y-1;
				q[++tot]={r,a,b,1,i,mod};
				q[++tot]={l-1,a,b,-1,i,mod};
			}
		}
	}
	for(int i=1;i<=N-5;i++)
		pos[i]=(i-1)/B+1,rr[pos[i]]=i;
	for(int i=N-5;i>=1;i--)ll[pos[i]]=i;
	sort(q+1,q+1+tot,[](node A,node B){return A.x<B.x;});
	int idx=1;
	while(idx!=tot+1&&!q[idx].x)idx++;
	for(int i=1;i<=n;i++){
		add(a[i],1);
		while(idx!=tot+1&&q[idx].x==i){
			int a=q[idx].a,b=q[idx].b;
			while(a<=N-5)
				Ans[q[idx].id]+=(query(min(N-5,b))-query(a-1))*q[idx].type,
				a+=q[idx].mm,b+=q[idx].mm;
			idx++;
		}
	}
	for(int i=1;i<=m;i++)cout<<Ans[i]<<"\n";
}