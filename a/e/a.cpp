#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,XY=PR(LL,LL)[N]);
	Sort(XY);
	vl dp;
	each(x,y,XY){
		ll di=ub(dp,y);
		if(di==len(dp))dp.eb(y);
		else dp[di]=y;
	}
	out=len(dp);
}
