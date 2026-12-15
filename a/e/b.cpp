#include "../../template/template.hpp"
#include "../../data-structure/dynamic-bitset.hpp"
#include "../../hashmap/hashmap.hpp"
#include "../../misc/rng.hpp"
using namespace yamada;

/* constexpr int NM_MAX=5'000'000; */
/* constexpr int N_MAX=500'000; */
/* constexpr int M_MAX=500'000; */

/* constexpr int N_DIV=1; */
/* ll N,M; */

/* ll cal_n_small(vvc<bool> &F){ */
/* 	vc<BitSet>bs(N,M); */

/* 	rep(i,N)rep(j,M)bs[i][j]=F[i][j]; */
/* 	return Iota(0,N)|SUM(i)->ll{ */
/* 		return Iota(i+1,N)|COUNT(j){ */
/* 			ll cnt=(bs[i]^bs[j]).count(); */
/* 			return cnt==1||cnt==2; */
/* 		}; */
/* 	}; */
/* } */
ll N,M;
ll cal_m_small(vvc<bool> &F){
	vc<u64> H(M);

	each(h,H)h=randint(0,1LL<<60);
	auto FH=F|MAP(f)->u64{
		return f|Enumerate|SUM(j,e)->u64{return H[j]*e;};
	}|rtov;

	HashMap<u64,int>cnt;
	each(h,FH)cnt[h]++;

	ll ans=Zip(F,FH)|SUM(f,h)->ll{
		return Iota(0,M)|SUM(l)->ll{
			u64 h1=h+(f[l]?-H[l]:H[l]);
			return cnt[h1];
		};
	};
	ans/=2;
	err(ans);
	vc H2=Zip(F,FH)|MAP(f,h)->vc<u64>{
		return Iota(0,M)|MAP(l)->u64{
			return h+(f[l]?-H[l]:H[l]);
		}|rtov;
	}|Join|rtov;
	Sort(H2);
	err(H2);
	ll K=len(H2);
	ll bns=0;
	for(ll l=0,r=0;l<K;l=r){
		while(r<K&&H2[l]==H2[r])++r;
		bns+=(r-l)*(r-l-1)/2;
	}
	ans+=bns/2;
	err(ans);
	ll cns=0;
	for(ll l=0,r=0;l<N;l=r){
		while(r<N&&FH[l]==FH[r])++r;
		cns+=(r-l)*(r-l-1)/2*M*(M-1)/2;
	}
	ans-=cns/2;
	return ans;
}

void yamada::solve()
{
	in(N,M);
	auto F=STR[N]()|MAP(s){
		bool pre=0;
		return s|MAP(c)->bool{bool ans=(c-'0')^pre;pre=c-'0';return ans;}|rtov;
	}|rtov;
	/* err(cal_m_small(F)); */
	out=cal_m_small(F);
	/* out=N<N_DIV?cal_n_small(F):cal_m_small(F); */
}
