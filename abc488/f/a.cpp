#include "../../template/template.hpp"
#include "../../graph/graph-template.hpp"
#include "../../modulo/binomial.hpp"
#include "../../modint/montgomery-modint.hpp"

using mint = LazyMontgomeryModInt<998244353>;
Binomial<mint> binom;
void yamada::solve()
{
	IN(N); N*=2;
	UnweightedGraph g=graph(N,N/2);
	vl fn(N);
	rep(u,N)each(v,g[u])if(u==v)fn[u]=1;
	mint ans=0;
	auto F=[&](ll cnt)->mint{ // 1-2^-cnt
		return -binom.inv(2).pow(cnt)+1;
	};
	auto G=[&](ll u)->mint{return fn[u]?1:F(len(g[u]));};
	ans+=Iota(0,N)|Sum<<G;

	auto A=Iota(0,N)|Map<<G|rtov;
	CumulativeSum cum(A);

	ans+=Iota(0,N)|SUM(i)->mint{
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
	};

	/* ans+=Product(Iota(0,N),Iota(0,N))|SUM(i,j)->mint{ */
	/* 	if(i==j)return 0; */
	/* 	if(fn[i])return G(j); */
	/* 	if(fn[j])return G(i); */
	/* 	ll cnt=0; each(k,g[i])cnt+=k==j; */
	/* 	if(!cnt)return F(len(g[i]))*F(len(g[j])); */

	/* 	mint bns=F(cnt-1); // 真ん中によって両方選ばれる */
	/* 	{// 真ん中でjだけ選ばれる */
	/* 		mint cns=binom.inv(2).pow(cnt); */
	/* 		cns*=F(len(g[i])-cnt); */
	/* 		bns+=cns; */
	/* 	} */
	/* 	{// 真ん中でiだけ選ばれる */
	/* 		mint cns=binom.inv(2).pow(cnt); */
	/* 		cns*=F(len(g[j])-cnt); */
	/* 		bns+=cns; */
	/* 	} */
	/* 	return bns; */
	/* }; */
	err(tof(ans));
	out=ans;
}
