#include<bits/stdc++.h>
using namespace std;
const int N=55;
int k;
priority_queue<int>a[N];
priority_queue<array<int,2>>q;
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>k;
	for(int i=1;i<=k;i++){
		int n;cin>>n;
		for(int j=1,x;j<=n;j++)
			cin>>x,a[i].push(x);
		q.push({a[i].top(),i}),a[i].pop();
	}
	while(q.size()>=3){
		auto [x,xi]=q.top();q.pop();
		auto [y,yi]=q.top();q.pop();
		auto [z,zi]=q.top();
		if(x<y+z&&x-y<z)
			return cout<<xi<<" "<<x<<" "<<yi<<" "<<y<<" "<<zi<<" "<<z<<"\n",0;
		q.push({y,yi});
		if(!a[xi].empty())q.push({a[xi].top(),xi}),a[xi].pop();
	}
	cout<<"NIE";
}