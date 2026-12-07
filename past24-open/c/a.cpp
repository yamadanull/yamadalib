#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,M,A=--LL*N);
	vl cnt(M);
	ll o=A|IndexIf<<[&](auto a){cnt[a]++;return Min(cnt)>=1;};
	out(o==N?-1:o+1);
}
