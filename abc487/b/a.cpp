#include "../../template/template.hpp"

void yamada::solve()
{
	IN(A,B);
	if(A*2<=B)DIE(-1);
	rep(t,1,infLL){
		if(A*2*MSK(t)>=B*(1LL<<t))DIE(t);
	}
}
