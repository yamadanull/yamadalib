#include "../../template/template.hpp"
#include "../../tree/convert-tree.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,K);
	auto g=rooted_tree(graph(N));
	IN(C=LL*N);
	vl dp(N,infLL);
	vl ep(N,infLL);
	[&](this auto dfs,ll u)->void{
		each(v,g[u])dfs(v);
		{
			Sort(g[u],[&](ll v0,ll v1)->bool{return ep[v0]-dp[v0]>ep[v1]-dp[v1];});
			vl EP,DP;
			each(v,g[u])EP.eb(ep[v]),DP.eb(dp[v]);
			CumulativeSum cum(DP);
			CumulativeSum dum(EP);
			ll n=len(g[u]);
			for(ll cnt=0;cnt*K<=n+K;cnt++){
				ll d=C[u]*cnt;
				ll md=min(n,cnt*K);
				d+=cum(0,md)+dum(md,n);
				amin(dp[u],d);
				if(cnt>0){
					ll e=C[u]*cnt;
					ll me=min(n,cnt*K-1);
					e+=cum(0,me)+dum(me,n);
					amin(ep[u],e);
				}
			}
		}
		{
			ll d=0;
			each(v,g[u]){
				d+=ep[v];
				amin(d,infLL);
			}
			amin(dp[u],d);
		}
		amin(dp[u],ep[u]);
	}(0);
	out(dp[0]);
}
