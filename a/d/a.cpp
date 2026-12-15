#include "../../template/multitest-template.hpp"
#include "../../modulo/binomial.hpp"
#include "../../modint/montgomery-modint.hpp"

using mint = LazyMontgomeryModInt<998244353>;
Binomial<mint> binom;
void yamada::solve()
{
	IN(N,A=LL*N);
	Sort(A);
	mint ans=binom.fac(N)*N;
	for(ll l=0,r=0;l<N;l=r){
		while(r<N&&A[l]==A[r])++r;
		mint bns=binom.fac(N-1);
		ll n=r-l;
		bns*=n*(n-1);
		ans-=bns;
	}
	out=ans;
}
