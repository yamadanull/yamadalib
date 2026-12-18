#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,H,W=LL*N);
	H-=N+1;
	if(H<0)DIE(-1);
	Sort(W,greater{});
	CumulativeSum cum(W);
	out=Iota(0LL,N+1)|MIN(l){
		ll rem=H-l*2;
		if(rem<0)return infLL;
		ll r=min(l+rem,N);
		return cum(0,l)/4+cum(l,r)/2+cum(r,N);
	};
}
