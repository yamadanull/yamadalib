#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(M,D,h,m);
	YesNo=M==12&&(D==23||D==24)&&(18<=h&&h<22);
}
