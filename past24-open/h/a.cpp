#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N,Q);
	auto B=Iota(0,N)|MAP(i){return abs(A[i+1]-A[i]);}|rtov;
	CumulativeSum cum(A);
	CumulativeSum dum(B);
	rep(Q){
		IN(l,r); --l;
		ll ans=0;
		ans+=cum(l,r)*2;
		ans+=A[l]+A[r-1];
		ans+=dum(l,r-1);
		out=ans;
	}
}
