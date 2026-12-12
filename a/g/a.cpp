#include "../../template/multitest-template.hpp"
#include "../../multiplicative-function/divisor-multiple-transform.hpp"
#include "../../modint/montgomery-modint.hpp"
using namespace yamada;

const int LG=23;
using mint = LazyMontgomeryModInt<1'000'000'007>;
mint cal(ll N,bool odd_only=false){
	if(N==0)return 0;
	vc<mint> cnt(N+1); // gcdがgである回数
	if(odd_only){
		rep(i,1,N+1,2){
			cnt[i]=mint((N/i+1)/2).pow(3);
		}
	}
	else{
		rep(i,1,N+1){
			cnt[i]=mint(N/i).pow(3);
		}
	}
	multiple_transform::mobius_transform(cnt);
	/* err(cnt); */
	return cnt|Enumerate|SUM(g,cnt)->mint{return cnt*g;};
}
void yamada::solve()
{
	IN(N);
	auto ans=Iota(0,LG)|MAP(t){return cal(N/(1<<t),true)*(1<<t);}|rtov;
	/* err(ans); */
	out=Sum(ans)+cal(N);
}
