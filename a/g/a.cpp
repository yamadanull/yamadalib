#include "../../template/template.hpp"
#include "../../segment-tree/lazy-segment-tree-utility.hpp"
#include "../../data-structure/union-find.hpp"

void yamada::solve()
{
	IN(N,M,P,Q,D);
	UnionFind uf(N),UF(N);
	rep(M){
		IN(u,v,w); --u; --v;
		if(w>=P){
			UF.unite(u,v);
		}
		if(w>=P+Q){
			uf.unite(u,v);
		}
	}
	sum_segtree<ll> seg(vl(N,0));
	vc<bool> vs(N);
	out=UF.groups()|SUM(GR)->ll{
		each(U,GR)seg.set(U,1);
		auto ans=GR|SUM(u0)->ll{
			if(vs[u0])return 0;
			auto gr=uf.enumerate(u0);
			each(u,gr)vs[u]=1;
			each(u,gr)seg.set(u,0);
			auto ans=gr|SUM(u){
				ll ans=len(gr)-1;
				ans+=seg(0,u);
				if(u+D+1<N)ans+=seg(u+D+1,N);
				return ans;
			};
			each(u,gr)seg.set(u,1);
			return ans;
		};
		each(U,GR)seg.set(U,0);
		return ans;
	};
}
