#include "../../template/template.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,A=LL*N);
	auto g=graph(N);
	auto[ans,bns,cns]=[&](this auto dfs,ll u,ll p)->array<i128,3>{ // 設ける、足りてる、いっこ足りない
		i128 ans=A[u];
		i128 bns=infLL;
		i128 cns=infLL;
		i128 dns=0; // 二個足りない
		each(v,g[u])if(v!=p){
			auto[a,b,c]=dfs(v,u);
			i128 nans=ans+min({a,b,c});
			i128 nbns=min({bns+min(b,a),cns+a});
			i128 ncns=min({cns+b,dns+a});
			i128 ndns=dns+b;
			ans=nans;
			bns=nbns;
			cns=ncns;
			dns=ndns;
		}
		return{ans,bns,cns};
	}(0,-1);
	out(min(ans,bns));
}
