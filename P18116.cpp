#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
inline void rd(int &x){
	char c=getchar_unlocked();x=0;
	bool f=0;
	while(c<'0'||c>'9')f|=(c=='-'),c=getchar_unlocked();
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar_unlocked();
	f?x=-x:0;
}
inline void print(int x){
	if(x>9)print(x/10);putchar_unlocked(x%10+'0');
}
int n,q,a[N],x[N],sum[N];
int pre[N],nxt[N];
void build(){
	vector<int>stk;
	for(int i=1;i<=n;i++){
		while(!stk.empty()&&a[stk.back()]<=a[i])stk.pop_back();
		pre[i]=0,stk.push_back(i);
		if(stk.size()<=1)continue;
		int l=0,r=stk.size()-2;
		while(l<=r){
			int mid=(l+r)>>1;
			if(a[stk[mid]]>=a[i]*2)l=mid+1,pre[i]=stk[mid];
			else r=mid-1;
		}
	}stk.clear();
	for(int i=n;i>=1;i--){
		while(!stk.empty()&&a[stk.back()]<=a[i])stk.pop_back();
		nxt[i]=n+1,stk.push_back(i);
		if(stk.size()<=1)continue;
		int l=0,r=stk.size()-2;
		while(l<=r){
			int mid=(l+r)>>1;
			if(a[stk[mid]]>=a[i]*2)l=mid+1,nxt[i]=stk[mid];
			else r=mid-1;
		}
	}
	for(int i=1;i<=n;i++)
		sum[i]=sum[i-1]+a[i];
}
int query(int b,int y,int r){
	int it=lower_bound(x+1,x+n+1,y)-x,ll=it-1,rr=it;
	int ans=b,now=0,flag=1;
	while(1){
		int pos=flag?rr:ll,d=abs(x[pos]-y);
		if(pos<1||pos>n||now+d>r)break;
		now+=d,y=x[pos];
		if(ans<a[pos]){
			int j=flag?ll:rr;
			if(j<1||j>n||ans<a[j])break;
			flag^=1;
			continue;
		}
		int it=flag?nxt[pos]-1:pre[pos]+1;
		if(flag){
			if(now+x[it]-y>r)
				it=upper_bound(x+pos,x+it+1,y+r-now)-x-1;
			ans+=sum[it]-sum[pos-1],rr=it+1;
		}
		else{
			if(now+y-x[it]>r)
				it=lower_bound(x+it,x+pos+1,y-r+now)-x;
			ans+=sum[pos]-sum[it-1],ll=it-1;
		}
		now+=abs(x[it]-y),y=x[it];
	}
	return ans;
}
void solve(){
	rd(n),rd(q);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=1;i<=n;i++)rd(x[i]);
	build();
	while(q--){
		int b,y,r;rd(b),rd(y),rd(r),print(query(b,y,r)),putchar_unlocked(' ');
	}puts("");
}
signed main(){
	int cid,t;rd(cid),rd(t);
	while(t--)solve();
}