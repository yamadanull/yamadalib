#include "../../template/template.hpp"
#include "../../data-structure-2d/wavelet-matrix.hpp"

void yamada::solve()
{
	IN(N,Q,BIND(L,R)=~PR(LL,LL)[N]);
	Sort(Zip(L,R));
	WaveletMatrix<ll> wm(R);
	while(Q--){
		IN(l,r);
		ll m=lb(L,r);
		out=N-wm.range_freq(0,m,l+1,1<<30);
	}
}
