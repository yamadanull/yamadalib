#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N);
	VV(ll,A,N,N); in(A);
	VV(ll,dp,N,N,infLL);
	dp[0][0]=0;
	vl DI{-1,0,0,1};
	vl DJ{0,-1,1,0};
	queue<pl>q;
	q.emplace(0,0);
	while(q.size()){
		auto[i,j]=q.front(); q.pop();
		err(i,j,dp[i][j]);
		each(di,dj,Zip(DI,DJ)){
			ll I=i+di;
			ll J=j+dj;
			if(!inLR(0,I,N))continue;
			if(!inLR(0,J,N))continue;
			bool fn=0;
			if((i+j)%2==0 && A[i][j]>A[I][J]){
				fn=1;
			}
			if((i+j)%2==1 && A[i][j]<A[I][J]){
				fn=1;
			}
			if(fn){
				if(amin(dp[I][J],dp[i][j]+1)){
					q.emplace(I,J);
				}
			}
		}
	}
	ll ans=dp.back().back();
	out(ans==infLL?-1:ans+1);
}
