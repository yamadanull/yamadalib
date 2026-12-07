#include "../../template/template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"

void yamada::solve()
{
	IN(N,Q,A=LL*N);
	min_segtree<ll>seg(A);
	max_segtree<ll>teg(A);
	rep(Q){
		IN(L,R); --L;
		ll mn=seg(L,R);
		ll mx=teg(L,R);
		out=min(abs(mn)+abs(mx-mn),abs(mx)+abs(mx-mn));
	}
}
