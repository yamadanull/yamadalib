#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,A,B);
	vl ans{infLL};
	ans.eb(N*A);
	ans.eb(Digits(N,10).size()*B);
	ans.eb((msb(N)+1)*A);
	auto dig=Digits(N,16);
	if(Max(dig)<10)ans.eb(len(dig)*B);
	err(ans);
	ll cns=Min(ans);
	ll bns=(ans|Find(cns))-ans.begin();
	out(bns,cns);
}
