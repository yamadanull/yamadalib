#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,X,A=LL*N);
	VV(bool,dp,N+1,3,0);
	VV(ll,ep,N+1,3,-1);
	dp[0][0]=1;
	auto F=[&](ll a,ll j)->ll{
		if(j==0)return a+X;
		if(j==1)return a*X;
		return a;
	};
	rep(i,N)rep(j,3)if(dp[i][j]){
		ll b=i==0?-1:F(A[i-1],j);
		rep(k,3){
			ll c=F(A[i],k);
			if(b<=c)dp[i+1][k]=1,ep[i+1][k]=j;
		}
	}
	if(!(dp[N]|Any))DIE(-1);
	str ans;
	str T="+*-";
	ll u=dp[N]|IndexIf;
	repr(i,1,N+1){
		ans+=T[u];
		u=ep[i][u];
	}
	out=ans|Reversed|rtos;
}
