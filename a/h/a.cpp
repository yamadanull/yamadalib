#include "../../template/multitest-template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"

void yamada::solve()
{
	IN(N,M,K);
	addmax_lazyseg<ll>segL(vl(M,0));
	addmax_lazyseg<ll>segR(vl(M,0));
	vvl Rs(M); // 前半後半にまたがっている
	rep(N){
		IN(L,R); --L;
		if(L<M){
			if(R<=M){
				segL.apply(L,R,1);
			}
			else{
				Rs[L].eb(R-M);
				segL.apply(L,M,1);
				segR.apply(0,R-M,1);
			}
		}
		else{
			segR.apply(L-M,R-M,1);
		}
	}
	/* err(segL.get()); */

	ll ans=segR();
	rep(l,M){ // zenhan choose l
		each(r,Rs[l]){
			segR.apply(0,r,-1);
		}
		if(segL[l]<=K){
			ll bns=segL[l]+segR();
			amax(ans,bns);
		}
	}
	out=N-ans;
}
