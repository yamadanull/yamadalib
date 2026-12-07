#include "../../template/template.hpp"
#include "../../graph/graph-template.hpp"

void yamada::solve()
{
	IN(N,M);
	VV(ll,dp,N,N,infLL);
	rep(i,N)dp[i][i]=0;
	rep(M){
		IN(a,b); --a; --b;
		dp[a][b]=dp[b][a]=1;
	}
	rep(k,N)rep(i,N)rep(j,N){
		amin(dp[i][j],dp[i][k]+dp[k][j]);
	}
	out=Iota(0,N-2)|Sum<<[&](auto u){
		return Iota(u+1,N-1)|Sum<<[&](auto v){
			return Iota(v+1,N)|CountIf<<[&](auto w){
				return dp[u][v]==dp[v][w] && dp[u][v]==dp[u][w] && dp[u][v]<infLL;
			};
		};
	};
}
