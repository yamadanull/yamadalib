#include "../../template/multitest-template.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,M);
	auto g=wgraph<ll>(N,M);
	vvl ws(N);
	rep(u,N){
		each(v,g[u])ws[u].eb(v.cost);
		ws[u]=mkuni(ws[u]);
	}
	vvl dp(N);
	rep(u,N)dp[u].resize(len(ws[u]));

	vc<array<ll,3>> wuv;
	rep(u,N)each(v,g[u])wuv.pb({v.cost,u,v.to});
	Sort(wuv);
	each(w,u,v,wuv){
		ll wi=lb(ws[u],w);
		ll wj=lb(ws[v],w);
		ll d=wi==0?0:dp[u][wi-1];
		amax(dp[v][wj],d+w);
		if(wj>0)amax(dp[v][wj],dp[v][wj-1]);
	}
	out(Max(dp|Join));
}
