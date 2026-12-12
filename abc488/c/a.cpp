#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,S=STR);
	ll K=S|Count('1');
	auto A=S|MAP(c)->ll{return c-'0';}|rtov;
	CumulativeSum cum(A);
	out=Iota(0,N-K+1)|MIN(l){
		ll r=l+K;
		return K-cum(l,r);
	};
}
