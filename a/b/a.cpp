#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,A=--INT*N);
	auto B=mkinv(A);
	B.eb(0);
	Reverse(B);
	out=B|Adjacent<2>|SUM(a,b)->ll{return abs(a-b);};
}
