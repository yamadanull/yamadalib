#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	CumulativeSum cum(A);
	map<ll,ll>cnt;
	ll ans=0;
	cnt[A[0]]++;
	rep(j,2,N){
		ll f0=-cum(0,j);
		ll suf=cum(j,N)+1;
		if(suf==0){
			ans+=(j-1)*(f0==0);
		}
		else if(f0%suf==0 && cnt.count(-f0/suf))ans+=cnt[-f0/suf];
		err(ans);
		cnt[cum(0,j)]++;
	}
	out(ans);
}
