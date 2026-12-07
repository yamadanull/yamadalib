#include "../../template/template.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	auto g=graph(N);
	auto check=[&](ll msk)->bool{
		rep(u,N)if(!(msk>>u&1)){
			ll cnt=0;
			each(v,g[u])cnt+=msk>>v&1;
			if(cnt<2)return 0;
		}
		return 1;
	};
	ll ans=infLL;
	rep(msk,1<<N)if(check(msk)){
		ll bns=0;
		rep(u,N)if(msk>>u&1)bns+=A[u];
		amin(ans,bns);
	}
	out(ans);
}
