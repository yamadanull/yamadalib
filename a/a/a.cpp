#include "../../template/template.hpp"

void yamada::solve()
{
	vl A{3,1,4,1,5,9,2,6,5,3,5};
	/* Sort(A); */
	auto it=A|Sorted|BSearch<<[&](auto a){return a>=8;};
	out=*it;
}
