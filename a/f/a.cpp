#include "../../template/template.hpp"
#include "../../data-structure/union-find.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N);
	vc<map<ll,ll>> sts(N);
	auto g=wgraph<ll>(N);
	vl A(N);
	[&](this auto dfs,ll u,ll p,ll cur)->void{
		A[u]=cur;
		each(v,g[u])if(v!=p){
			dfs(v,u,cur^v.cost);
		}
	}(0,-1,0);

	rep(u,N){
		sts[u][A[u]]++;
	}
	vc<tuple<ll,ll,ll>> es;
	rep(u,N)each(v,g[u])if(u<v)es.eb(v.cost,u,v);
	Sort(es);
	UnionFind uf(N);
	ll ans=0;
	each(w,u,v,es){
		auto F=[&](ll u,ll v){
			each(x,c,sts[v]){
				if(sts[u].count(x^w)){
					ans+=c*sts[u][x^w];
				}
			}
			each(x,c,sts[v]){
				sts[u][x]+=c;
			}
		};
		uf.unite(u,v,F);
	}
	out=ans;
}
