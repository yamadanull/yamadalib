#include "../../template/template.hpp"
#include "../../dp/chmin-top2.hpp"
#include "../../shortest-path/bfs.hpp"
#include "../../tree/tree-query.hpp"

void yamada::solve()
{
	IN(N,M,Q,S=STR);
	auto g=graph(N,M);

	vc<bool> vis(N);
	vl dep(N);
	auto dfs=[&](this auto dfs,ll u,ll d=0)->void{
		dep[u]=d;
		vis[u]=1;
		each(v,g[u])if(!vis[v])dfs(v,d+1);
	};
	vl pos;
	rep(u,N)if(len(g[u])>=3)pos.eb(u);
	if(pos.empty()){
		ll st=-1;
		rep(u,N)if(len(g[u])==1)st=u;
		if(st<0){
			if(N%3){
				rep(Q)out("Yes");
				return;
			}
			st=0;
		}
		dfs(st);
		err(dep);

		vl cnt(3);
		auto flip=[&](ll u){ cnt[dep[u]%3]^=1; };
		rep(u,N)if(S[u]=='1')flip(u);
		while(Q--){
			IN(x); --x;
			flip(x);
			YesNo(Min(cnt)==Max(cnt));
		}
		return;
	}
	dfs(pos[0]);
	err(dep);
	rep(u,N)if(dep[u]%3&&len(g[u])>=3){
		rep(Q)out("Yes");
		return;
	}
	{
		queue<ll>q;
		vp dp(N,mkp(infLL,infLL));
		vp ep(N,mkp(infLL,infLL));
		rep(u,N)if(dep[u]%3==0){
			dp[u]={0,u};
			q.emplace(u);
		}
		while(!q.empty()){
			ll u=q.front(); q.pop();
			each(v,g[u]){
				if(ChminTop2(dp[v],ep[v],mkp(dp[u].fi+1,dp[u].se)))q.emplace(v);
				if(ChminTop2(dp[v],ep[v],mkp(ep[u].fi+1,ep[u].se)))q.emplace(v);
			}
		}
		err(dp);
		err(ep);
		rep(u,N){
			if(dep[u]%3==0){
				if(ep[u].fi<=2){
					rep(Q)out("Yes");
					return;
				}
			}
			else{
				if(dp[u].fi>=3){
					rep(Q)out("Yes");
					return;
				}
			}
		}
	}
	bool ans=1;
	auto flip=[&](ll u){
		if(dep[u]%3)ans^=1;
	};
	rep(u,N)if(S[u]=='1')flip(u);
	while(Q--){
		IN(x); --x;
		flip(x);
		YesNo(ans);
	}
}
