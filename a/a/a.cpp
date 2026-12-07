#include "../../template/multitest-template.hpp"
 
const int LG=7;
void yamada::solve()
{
	IN(N,A=LL*N);
	ll sumor=0;
	vl cnt(1<<LG);
	each(a,A)cnt[a]++;
	each(a,A)sumor|=a;
 
	ll ans=0;
	repr(t,LG){
		if(!gbit(sumor,t))continue;
		ll msk=sumor&~MSK(t+1);
		each(a,A)if(a>>t&1)msk&=~a;
		vl dp(1<<LG,infLL); // tが0であるものを最低限採用してmskを全部立たせる
		dp[0]=0;
		rep(nsk,1<<LG)if((msk&nsk)==nsk){
			rep(ksk,1<<LG)if(cnt[ksk]){
				amin(dp[(nsk|ksk)&msk],dp[nsk]+1);
			}
		}
		ll bns=-dp[msk];
		rep(a,1<<LG)if(!gbit(a,t))bns+=cnt[a];
		if(bns<N)amax(ans,bns);
	}
	out=ans;
}
