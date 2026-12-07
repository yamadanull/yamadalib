#include "../../template/multitest-template.hpp"
#include "../../shortest-path/bfs.hpp"
#include "../../tree/tree-query.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,U=--LL,V=--LL);
	auto g=graph(N);
	Tree tree(g);
	ll dist=tree.len(U,V);
	vc<int> distto3;
	{
		vc<int> st;
		rep(u,N)if(len(g[u])>=3)st.eb(u);
		distto3=bfs(g,st);
	}
	auto cal=[&](ll u,ll v)->ll{
		ll d=tree.len(u,v);
		ll m=tree.jump(u,v,d/2);
		if(distto3[m]<0)return infLL;
		return d/2+distto3[m];
	};

	ll ans=infLL;
	if(dist%2){
		rep(l,N)if(len(g[l])==1){
			ll dU=tree.len(U,l);
			ll dV=tree.len(V,l);
			if(dU>dV){
				swap(dU,dV);
				swap(U,V);
			} // U をlに持ってくる
			ll U1=tree.jump(U,l,dU);
			ll V1=tree.jump(V,l,dU+1);
			err(l,U1,V1);
			ll bns=dU+1+cal(U1,V1);
			amin(ans,bns);
		}
	}
	else{
		amin(ans,cal(U,V));
	}
	rep(l,N)if(len(g[l])==1){
		ll d=max(tree.len(U,l),tree.len(V,l));
		amin(ans,d);
	}
	out(ans);
}
