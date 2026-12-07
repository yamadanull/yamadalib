#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(X,K);
	ll mn=K%2==0?K/2*3:K/2*3+1;
	ll mx=K%2==0?K/2*5:K/2*5+3;
	YESNO(mn<=X&&X<=mx);
}
