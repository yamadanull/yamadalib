#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,K,S=STR);
	ll ans=0;
	each(c,S)if(c=='7')++ans;
	YesNo(ans>=K);
}
