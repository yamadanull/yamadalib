#include "../../template/multitest-template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"

void yamada::solve()
{
	IN(N,M);
	addmax_lazyseg<ll>seg(vl(M,0));
	rep(N){
		IN(l,r); --l;
		seg.apply(l,r,1);
	}
	out(N-seg());
}
