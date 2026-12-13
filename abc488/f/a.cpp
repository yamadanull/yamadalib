#include "../../template/template.hpp"
/* #include "../../graph/graph-template.hpp" */
/* #include "../../modulo/binomial.hpp" */
/* #include "../../modint/montgomery-modint.hpp" */

using mint = LazyMontgomeryModInt<998244353>;
Binomial<mint> binom;
void yamada::solve()
{
	IN(N); N*=2;
	UnweightedGraph g=graph(N,N/2);
	auto fn=Iota(0,N)|MAP(u)->ll{return g[u]|Contains(u);};
	auto F=[&](ll cnt)->mint{ // 1-2^-cnt
		return -binom.inv(2).pow(cnt)+1;
	};

	auto A=Iota(0,N)|MAP(u){return fn[u]?mint(1):F(len(g[u]));}|rtov;
	CumulativeSum cum(A);

	out=Iota(0,N)|SUM(i){
		Sort(g[i]);
		ll n=len(g[i]);
		mint bns=cum()-A[i];
		if(fn[i])return bns;
		for(ll l=0,r=0;l<n;l=r){
			while(r<n&&g[i][l]==g[i][r])++r;
			ll j=g[i][l];
			bns-=A[j];
		}
		bns*=A[i];
		mint ans=0;
		for(ll l=0,r=0;l<n;l=r){
			while(r<n&&g[i][l]==g[i][r])++r;
			ll cnt=r-l;
			ll j=g[i][l];
			if(fn[j]){ans+=A[i];continue;}
			ans+=F(cnt-1); // 真ん中によって両方選ばれる
			{// 真ん中でjだけ選ばれる
				mint cns=binom.inv(2).pow(cnt);
				cns*=F(len(g[i])-cnt);
				ans+=cns;
			}
			{// 真ん中でiだけ選ばれる
				mint cns=binom.inv(2).pow(cnt);
				cns*=F(len(g[j])-cnt);
				ans+=cns;
			}
		}
		return ans+bns;
	}|FN(a){return a+cum();};
}
