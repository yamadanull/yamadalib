#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,K,X,A=LL*N);
	Sort(A,greater{});
	if(A[K-1]<X)DIE(-1);
	each(a,A|Take(K))cout<<a;
}
