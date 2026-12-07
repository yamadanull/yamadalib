#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N);
	VV(ll,dp,N,N+1,infLL);
	dp[0][0]=0;
	rep(i,N-1){
		IN(l,p); --l;
		rep(j,N+1){
			if(j<N&&j>=l)amin(dp[i+1][j+1],dp[i][j]+p);
			amin(dp[i+1][j],dp[i][j]);
		}
	}
	IN(l,p); --l;
	ll ans=infLL;
	rep(j,l,N+1)amin(ans,dp.back()[j]+p);
	out(ans==infLL?-1:ans);
}
