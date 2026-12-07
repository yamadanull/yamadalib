#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(H,W,A=LL*W*H,B=LL*W*H);
	auto P=mkiota(H);
	auto Q=mkiota(W);
	bool ans=0;
	/* err(A); */
	/* err(B); */
	do{
		do{
			ans|=Iota(0LL,H)|All<<[&](auto i){
				return Iota(0LL,W)|All<<[&](auto j){return A[P[i]][Q[j]]==B[i][j];};
			};
		}while(nxp(P));
	}while(nxp(Q));
	YesNo(ans);
}
