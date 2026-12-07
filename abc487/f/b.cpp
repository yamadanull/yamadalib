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
	vl fp(N,infLL);
	[&](this auto dfs,ll u)->void{
		each(v,g[u])dfs(v);
		dp[u]=0;
		each(v,g[u]){
			dp[u]+=ep[v];
			amin(dp[u],infLL);
		}
		{
			fp[u]=ep[u]=C[u];
			Sort(g[u],[&](ll v0,ll v1)->bool{return ep[v0]-dp[v0]>ep[v1]-dp[v1];});
			each(ei,v,g[u]|Enumerate){
				ep[u]+=ei<K?dp[v]:ep[v];
				fp[u]+=ei<K-1?dp[v]:ep[v];
				amin(ep[u],infLL);
			}
		}
		{
			Sort(g[u],[&](ll v0,ll v1)->bool{return fp[v0]-ep[v0]<fp[v1]-ep[v1];});
			ll e=0;
			each(ei,v,g[u]|Enumerate){
				e+=ei==0?fp[v]:ep[v];
			}
			amin(ep[u],e);
		}
		amin(ep[u],fp[u]);
		amin(dp[u],ep[u]);
	}(0);
	out(ep[0]);
}
