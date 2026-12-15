#include "../../template/template.hpp"

void yamada::solve()
{
	vl A{3,1,4,1,5};
	A|Enumerate|Each<<[&](auto&& i,auto&& a){a+=i;};
	err(A);
}
