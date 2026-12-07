#include "../../template/template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	struct state{
		vl dp;
		vp hist;
	};
	auto add=[&](state& dp,ll a){
		auto di=lb(dp.dp,a);
		dp.hist.eb(di,dp.dp[di]);
		dp.dp[di]=a;
		return di;
	};
	auto del=[&](state& dp){
		auto[i,d]=dp.hist.back(); dp.hist.pop_back();
		dp.dp[i]=d;
		return i;
	};
	state dpl,dpr; dpl.dp=dpr.dp=vl(N+1,infLL); dpl.dp[0]=dpr.dp[0]=-infLL;
	each(a,A|Reversed)add(dpr,-a);
	ll lis=lb(dpr.dp,N+1)-1;
	min_segtree<ll> seg(Iota(0,lis+1)|MAP(i){return dpl.dp[i]+dpr.dp[lis-i];}|rtov); // dpl の位置が添字
	each(a,A){
		{
			ll j=del(dpr);
			ll i=lis-j;
			seg.set(i,dpl.dp[i]+dpr.dp[j]);
		}
		out=seg()<0?lis+1:lis;
		{
			ll i=add(dpl,a);
			ll j=lis-i;
			seg.set(i,dpl.dp[i]+dpr.dp[j]);
		}
	}
}
