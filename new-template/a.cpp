#include "template.hpp"

void yamada::solve()
{
	vl A{1,1,4,5,1,4};
	out=A|MAP(a){return a*a;};
}
