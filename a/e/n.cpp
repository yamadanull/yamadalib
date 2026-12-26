#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,K,BIND(A,B,C)=~TP(LL,LL,LL)[N]);
	auto cost=[&](vl D)->ll{
		ll ans=0;
		ans+=Sum(D)*Sum(D);
		ans+=range(N)|SUM(i){
			return (A[i]+A[i]+C[i]*(D[i]-1))*D[i]/2;
		};
		return ans;
	};
	ll ans=0;
	auto F=[&](vl D){
		if(cost(D)<=K)amax(ans,Sum(D));
	};
	auto B2=B|MAP(b){return b+1;}|rtov;
	RangeProduct(B2,F);
	out=ans;
}
