#include "../../template/template.hpp"

void yamada::solve()
{
	vl A{3,1,4,1,5};
	/* out=A|Count(1); */
	out=A|COUNT(a){return a%2==1;};
}
