#include "../../template/template.hpp"
#include "../../modint/montgomery-modint.hpp"
#include "../../data-structure-2d/wavelet-matrix.hpp"

using mint = LazyMontgomeryModInt<998244353>;
void yamada::solve()
{
	IN(N,A=--LL*N);
	/* mint ans=[&](this auto dfs,ll R)->mint{ */ // O(N^2)
	/* 	if(R==0)return 0; */
	/* 	mint ans=0; */
	/* 	if(A[0]>A[R]){ */
	/* 		Reverse(A|Take(R+1)); */
	/* 		ans+=1; */
	/* 	} */
	/* 	ans+=dfs(R-1); */
	/* 	ll len=1; */
	/* 	rep(i,R)if(A[i]>A[R])++len; */
	/* 	/1* err(A,R,len); *1/ */
	/* 	if(len>=2)ans+=((mint)2).pow(len-2); */
	/* 	return ans; */
	/* }(N-1); */
	WaveletMatrix<ll> wm(A);
	mint ans=[&](this auto dfs,ll R,ll l,ll r,bool rev)->mint{
		if(R==0)return 0;

		mint ans=0;
		if(A[rev?r:l]>A[rev?l:r]){
			ans+=1;
			rev^=1;
		}
		ll nxl=rev?l+1:l;
		ll nxr=rev?r:r-1;
		ans+=dfs(R-1,nxl,nxr,rev);
		ll len=wm.range_freq(l,r+1,A[rev?l:r],N);
		if(len>=2)ans+=((mint)2).pow(len-2);
		return ans;
	}(N-1,0,N-1,false);
	out(ans);
}
