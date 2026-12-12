#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,M,K); --K;
	auto A=mkiota(N);
	rotate(A.begin(),A.begin()+1,A.end());
	/* ll cnt=0; */
	rep(M){
		/* err(A,tog(cnt++,5)); */
		ll a=A[0];
		if(a==0)break;
		rotate(A.begin(),A.begin()+1,A.begin()+a+1);
	}
	out(A[K]+1);
}
