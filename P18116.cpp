#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5;
int T,n,q,a[N],x[N];
array<int,4>g[N];
int ansnow[N];
int pres[N],sum[N];
int baoli();
int solve();
inline void rd(int &x){
	char c=getchar_unlocked();x=0;
	bool f=0;
	while(c<'0'||c>'9')f|=(c=='-'),c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
	f?x=-x:0;
}
inline void print(int x){
	if(x>9)print(x/10);putchar(x%10+'0');
}
signed main(){
    // ios::sync_with_stdio(0);cin.tie(0);
    // freopen("brave.in","r",stdin);
    // freopen("brave.out","w",stdout);
	int cid;rd(cid),rd(T);
    if(cid<=12)return baoli();
    if(cid<=17)return solve();
    return baoli();
    // while(T--){
    //     cin>>n>>q;
    //     for(int i=1;i<=n;i++)cin>>a[i];
    //     for(int i=1;i<=n;i++)cin>>x[i];
    //     for(int i=1;i<=q;i++)cin>>e[i][0]>>e[i][1]>>e[i][2],e[i][3]=i;
    //     sort(e+1,e+q+1,[](auto A,auto B){return A[0]<B[0];});
    //     vector<array<int,2>>lis;
    //     int l=0,r=n,ans=0;
    //     while(l<=r){
    //         int mid=(l+r)>>1;
    //         if(x[mid]<e[1][1])l=mid+1,ans=mid;
    //         else r=mid-1;
    //     }
    //     l=ans,r=ans+1;
    //     for(int i=1;i<=q;i++){
    //         int b=e[i][0],y=e[i][1],t=e[i][2],id=e[i][3];
    //     }
    // }
}
int solve(){
    while(T--){//对齐到从 x_1-1 出发
        // cin>>n>>q;
		rd(n),rd(q);
        for(int i=1;i<=n;i++)rd(a[i]),sum[i]=sum[i-1]+a[i];
        for(int i=1;i<=n;i++)rd(x[i]);
        for(int i=1;i<=n;i++)pres[i]=max(pres[i-1],2*a[i]-sum[i]);
        while(q--){
            int b,y,t;rd(b),rd(y),rd(t);
            t-=x[1]-1-y,y=x[1]-1;
            if(t<0){
				print(b),putchar(' ');continue;
            }
            int l=1,r=n,ans=0;
            while(l<=r){
                int mid=(l+r)>>1;
                if(x[mid]-y<=t)l=mid+1,ans=mid;
                else r=mid-1;
            }
            l=0,r=ans,ans=0;
            while(l<=r){
                int mid=(l+r)>>1;
                if(pres[mid]<=b)l=mid+1,ans=mid;
                else r=mid-1;
            }
            print(b+sum[ans]),putchar(' ');
        }
        puts("");
    }return 0;
}
int baoli(){
    while(T--){
        rd(n),rd(q),x[0]=-1e9-1;
        for(int i=1;i<=n;i++)rd(a[i]);
        for(int i=1;i<=n;i++)rd(x[i]);
        while(q--){
            int b,y,t;rd(b),rd(y),rd(t);
            int l=0,r=n,ans=0;
            while(l<=r){
                int mid=(l+r)>>1;
                if(x[mid]<y)l=mid+1,ans=mid;
                else r=mid-1;
            }
            l=ans,r=ans+1;
            while(t&&r<=n){
                bool flag=0;
                t-=x[r]-y,y=x[r];
                if(t<0)break;
                if(b>=a[r])b+=a[r++],flag=1;
                else{
                    while(t){
                        t-=y-x[l],y=x[l];
                        if(t<0)break;
                        if(b>=a[l])b+=a[l--],flag=1;
                        else break;
                        if(l<=0)break;
                    }
                    if(l<=0)break;
                }
                if(!flag)break;
            }
			print(b),putchar(' ');
        }
        puts("");
    }return 0;
}