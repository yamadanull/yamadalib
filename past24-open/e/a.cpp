#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	map<ll,ll>mp;
	each(a,A)mp[a]++;
	ll ans=0;
	each(a,c,mp)ans+=c==1;
	out=ans;
}
