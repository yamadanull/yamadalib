#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	CumulativeSum cum(A);
	ll ans=0;
	rep(i,1,N)rep(j,i+1,N){
		ans+=cum(0,i)*cum(j,N)==cum(i,j);
	}
	out(ans);
}
