#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,L,S=STR);
	vl dp(N+1,infLL);
	dp[0]=0;
	rep(i,N){
		rep(j,i+1,N+1){
			if(j-i>=L)break;
			amin(dp[j],dp[i]+1);
			if(j<N&&S[j]==S[i])break;
		}
	}
	out(dp[N]);
}
