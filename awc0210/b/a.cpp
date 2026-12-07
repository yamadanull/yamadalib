#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,S=STR);
	ll ans=0;
	each(c,S){
		if(c=='W')ans+=3;
		else ans=max(0LL,ans-1);
	}
	out(ans);
}
