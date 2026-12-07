#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(S=STR,T=STR);
	ll N=len(S);
	ll M=len(T);
	ll lim=N; // 最小採用個数
	{
		IN(U=STR);
		ll cur=N;
		ll cnt=0;
		each(c,U){
			if(c=='A'){
				++cur;
				++cnt;
			}
			else{
				cur=max(0LL,cur-1);
			}
		}
		if(cur!=M)DIE("No");
		lim=max(0LL,M-cnt);
	}
	VV(ll,dp,N+1,M+1,-infLL);
	dp[0][0]=0;
	rep(i,N+1)rep(j,M+1)if(dp[i][j]>=0){
		if(i<N&&j<M&&S[i]==T[j]){
			amax(dp[i+1][j+1],dp[i][j]+1);
		}
		if(i<N)amax(dp[i+1][j],dp[i][j]);
		if(j<M)amax(dp[i][j+1],dp[i][j]);
	}
	YesNo=dp[N][M]>=lim;
}
