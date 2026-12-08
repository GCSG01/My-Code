#include<bits/stdc++.h>
using namespace std;
const int N=5e5+5;
int n,m;
#define ls p<<1
#define rs p<<1|1
#define mid ((l+r)>>1)
struct mat{
	int mx,hmx,tag,htg;
}tr[N<<2];
void build(int l,int r,int p){
	if(l==r){
		return ;
	}
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m,build(1,n,1);
	while(m--){
		int op,l,r,k;cin>>op>>l>>r;
		if(op==1){
			cin>>k;
		}
		else if(op==2){
			cin>>k;
		}
		else if(op==3){
		}
		else if(op==4){
		}
		else if(op==5){
		}
	}
}