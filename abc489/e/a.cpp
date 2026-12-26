#include "../../template/template.hpp"
#include "../../data-structure-2d/wavelet-matrix.hpp"

void yamada::solve()
{
	IN(M,N);
	vl L,R;
	rep(M){
		IN(s,l); --s;
		L.eb(s);
		R.eb(s+l);
	}
	Sort(Zip(L,R));
	WaveletMatrix<ll>wm(R);
	out=range(M)|SUM(i)->ll{
		ll r=ub(L,R[i]);
		return wm.range_freq(i+1,r,L[i]+N,1<<30);
	};
}
