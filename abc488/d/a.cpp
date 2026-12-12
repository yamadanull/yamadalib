#include "../../template/template.hpp"
#include "../../tree/tree-query.hpp"
#include "../../graph/graph-compress.hpp"
#include "../../graph/namori.hpp"
using namespace yamada;

ll cal(UnweightedGraph g){
	ll N=len(g);
	Namori<ll> nam(N);
	rep(u,N)each(v,g[u])nam.add_edge(u,v);

	ll n=len(nam.loop);
	vl cnt(n);
	rep(li,n){
		Tree t(nam.aux[li]);
		rep(u,len(nam.aux[li])){
			cnt[modulo(t.depth(u)-li,n)]++;
		}
	}
	return cnt|SUM(c){return c*(c-1)/2;};
}

void yamada::solve()
{
	IN(N,P=--LL*N);
	UnweightedGraph g(N);
	rep(i,N)g[i].eb(P[i]);
	auto subs=ConnectedComponents(g);
	out=subs|SUM(sub){return cal(sub.g);};
}
