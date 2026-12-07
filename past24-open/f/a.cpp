#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N,Q);
	auto B=mkrui(A);
	rep(Q){
		IN(x);
		auto o=lb(B,x);
		out=o==N+1?-1:o;
	}
}
