#include "../../template/template.hpp"

void yamada::solve()
{
	vl A{1,1,4,5,1,4};
	A|RLE|EACH(a){if(len(a)>=2)each(e,a)e+=100;};
	err(A);
}
