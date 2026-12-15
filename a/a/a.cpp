#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,S=STR);
	out=S|RLE|COUNT(s){return len(s)>=2;};
}
