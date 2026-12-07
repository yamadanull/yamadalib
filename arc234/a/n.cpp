#include "../../template/template.hpp"
using namespace yamada;

ll naive(vc<int> A){
	ll N=len(A);
	ll ans=0;
	ll cnt=0;
	vvc<int> lg;
	err(A);
	[&](this auto dfs,ll L,ll R)->void{
		/* err(L,R,A); */
		if(A[L]>A[R]){
			Reverse(A|Take(R+1)|Drop(L));
			err(A);
			++ans;
		}
		if(L<R){
			++cnt;
			dfs(L,R-1);
			dfs(L+1,R);
		}
	}(0,N-1);
	return ans;
}

void yamada::solve()
{
	/* IN(N); */
	/* pair<ll,vc<int>> mx=mkp(0,vc<int>()); */
	/* nxp(N,[&](auto P){ */
	/* 	ll niv=naive(P); */
	/* 	amax(mx,mkp(niv,P)); */
	/* 	/1* err(P,niv); *1/ */
	/* }); */
	/* err(mx); */
	naive({1,2,3,4,0});
}
