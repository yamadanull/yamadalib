#include "../../template/template.hpp"
#include "../../graph/graph-template.hpp"
using namespace yamada;

vc<bool> naive(vvc<int> g){
	ll N=len(g);
	VV(bool,memo,N,N);
	rep(u,N)each(v,g[u])memo[u][v]=memo[v][u]=1;
	vc<bool> dp(1<<N,true);
	queue<ll> q;
	q.emplace(0);
	dp[0]=false;
	while(!q.empty()){
		auto msk=q.front(); q.pop();
		rep(a,N)rep(b,N)if(memo[a][b])rep(c,N)if(a!=c && memo[b][c]){
			ll nsk=msk^1<<a^1<<b^1<<c;
			if(dp[nsk])dp[nsk]=0,q.emplace(nsk);
		}
	}
	return dp;
}

void yamada::solve()
{
	IN(N,M,Q,S=STR);
	auto g=graph(N,M);
	auto niv=naive(g);

	ll msk=0;
	rep(u,N)if(S[u]=='1')msk|=1<<u;
	while(Q--){
		IN(x); --x;
		msk^=1<<x;
		YesNo(!niv[msk]);
	}
}
