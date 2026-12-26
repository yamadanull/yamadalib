#include "../../template/template.hpp"
#include "../../data-structure/union-find.hpp"
#include "../../graph/namori.hpp"

void yamada::solve()
{
	IN(N,A=--LL*N);
	UnionFind uf(N);
	rep(i,N)uf.unite(i,A[i]);
	auto grs=uf.groups();
	each(gr,grs)Sort(gr);
	vp belong(N);
	rep(gi,len(grs))rep(gj,len(grs[gi]))belong[grs[gi][gj]]={gi,gj};
	out=grs|SUM(gr){
		Sort(gr);
		ll n=len(gr);
		Namori<ll> nam(n);
		/* each(u,gr)nam.add_edge(lb(gr,u),lb(gr,A[u])); */
		each(u,gr)nam.add_edge(belong[u].se,belong[A[u]].se);
		return len(nam.aux);
	};
}
