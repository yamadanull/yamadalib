#include "../../template/template.hpp"
#include "../../hashmap/hashmap.hpp"
#include "../../misc/rng.hpp"

void yamada::solve()
{
	IN(N,M);
	auto F=STR[N]()|MAP(s){
		bool pre=0;
		return s|MAP(c)->bool{bool ans=(c-'0')^pre;pre=c-'0';return ans;}|rtov;
	}|rtov;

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
	vc<u64> FH2=Zip(F,FH)|MAP(f,h){
		return Iota(0,M)|MAP(l)->u64{
			return h+(f[l]?-H[l]:H[l]);
		};
	}|Join|rtov;
	err(FH);
	Sort(FH2);
	Sort(FH);
	ll K=len(FH2);
	ll bns=0;
	for(ll l=0,r=0;l<K;l=r){
		while(r<K&&FH2[l]==FH2[r])++r;
		bns+=(r-l)*(r-l-1)/2;
	}
	ll cns=0;
	for(ll l=0,r=0;l<N;l=r){
		while(r<N&&FH[l]==FH[r])++r;
		cns+=(r-l)*(r-l-1)/2*M;
	}
	err(ans,bns,cns);
	out=(ans+bns-cns)/2;
}
