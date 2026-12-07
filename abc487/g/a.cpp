#include "../../template/template.hpp"
#include "../../set-function/zeta-mobius-transform.hpp"

void yamada::solve()
{
	IN(N,BIND(A,B)=~PR(LL,LL)[N]);
	vl C(1<<N);
	vc<i128>L(1<<N,1);
	rep(msk,1<<N){
		rep(i,N)if(msk>>i&1){
			L[msk]*=A[i]/gcd(A[i],L[msk]);
			if(amin(L[msk],infLL))break;
		}
		rep(i,N)if(msk>>i&1){
			C[msk]+=B[i];
		}
	}
	auto check=[&](ll K)->bool{
		vc<i128> cnt(1<<N);
		rep(msk,1,1<<N){
			cnt[msk]=K/L[msk];
			if(popcnt(msk)%2==0)cnt[msk]*=-1;
		}
		subset_zeta_transform(cnt);
		rep(msk,1,1<<N){
			if(cnt[msk]<C[msk])return 0;
		}
		return 1;
	};
	ll ans=bsearch<ll>(infLL,0,check);
	out(ans);
}
