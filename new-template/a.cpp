#include "template.hpp"

void yamada::solve()
{
	vl A{1,1,4,5,1,4};
	YesNo=A|Enumerate|ANY(i,a){return a+i==1;};
}
