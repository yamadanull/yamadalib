#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,S=STR);
	each(c,S){
		out(c=='A'?"Alpha":c=='B'?"Bravo":"Charlie");
	}
}
