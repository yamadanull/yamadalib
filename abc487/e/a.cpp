#include "../../template/template.hpp"
#include "../../modint/montgomery-modint.hpp"
using namespace yamada;

ll F(ll N){
	vl vis(N);
	for(ll u=0,d=0;;d++,u=((u+1)*10-1)%N){
		if(vis[u]){
			if(u!=0)return -1;
			return d;
		}
		vis[u]=1;
	}
	return -1;
}

using mint = LazyMontgomeryModInt<998244353>;
void yamada::solve()
{
	IN(A,B,K);
	i128 S=F(A);
	i128 T=F(B);
	err(S,T);
	if(S<0)DIE(-1);
	if(T<0){
		DIE(mint(10).pow(S*K)-1);
	}
	ll U=S*T/gcd(S,T);
	auto check=[&](i128 x)->bool{ // 9がx個
		ll bns=x/U;
		ll ans=x/S-bns;
		return ans>=K;
	};
	ll ans=bsearch<ll>(infLL,0,check);
	if(ans==infLL)out(-1);
	else out(mint(10).pow(ans)-1);
}
