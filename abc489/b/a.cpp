#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,M);
	set<pl>st;
	rep(M){
		IN(a,b);
		if(a>b)swap(a,b);
		st.insert(mkp(a,b));
	}
	out=len(st);
}
