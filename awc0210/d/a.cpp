#include "../../template/template.hpp"
#include "../../modint/montgomery-modint.hpp"

using mint = LazyMontgomeryModInt<998244353>;
void yamada::solve()
{
	IN(N,M,X);
	VV(mint,dp,N+1,M);
	dp[0][0]=1;
	rep(i,N){
		IN(a,b);
		rep(j,M){
			dp[i+1][modulo(j+a,M)]+=dp[i][j];
			dp[i+1][modulo(j-b,M)]+=dp[i][j];
		}
	}
	out(dp[N][X]);
}
