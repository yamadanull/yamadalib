#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	Sort(A);
	rep(i,N){
		if(A[i]%3!=2)DIE(A[i]);
	}
	out=-1;
}
