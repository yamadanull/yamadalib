#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,C);
	ll ans=0;
	rep(i,1,N+1){
		if(N%i==C)ans++;
	}
	out=ans;
}
