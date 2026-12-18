#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,M,P=LL*N,W=LL*M);
	rep(i,M)W[i]+=i;
	rep(i,1,M)amax(W[i],W[i-1]);
	out=P|MAP(p){ return ub(W,p); }|rtov;
}
