#include "../../template/template.hpp"
#include "../../shortest-path/bfs.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,M,K,A=LL*N);
	vc g(K,UnweightedGraph(N));
	rep(M){
		IN(u,v,C); --u; --v;
		rep(t,K)if(C>>t&1){
			g[t][u].eb(v);
		}
	}
	vvc<int> dp;
	rep(t,K){
		vc<int> st;
		rep(i,N)if(A[i]>>t&1)st.eb(i);
		auto d=bfs(g[t],st);
		each(e,d)if(e<0)e=inf;
		dp.eb(d);
	}
	err(dp);
	IN(Q);
	rep(Q){
		IN(i,x); --i;
		ll ans=A[i];
		repr(t,K)if(!(A[i]>>t&1)){
			ll d=dp[t][i];
			if(d<=x){
				ans|=1LL<<t;
				x-=d;
			}
		}
		out=ans;
	}
}
