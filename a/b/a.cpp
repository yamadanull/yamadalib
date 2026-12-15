#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,K);
	if(YESNO=K<=N+1){
		out(N+1);
		vl ans(N+1,1);
		ans[1]=3;
		rep(i,2,N+1)ans[i]=ans[i-1]*2;
		out(ans);
	}
}
