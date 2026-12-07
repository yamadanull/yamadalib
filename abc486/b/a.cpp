#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,M,A=LL*N);
	set<ll> st;
	each(a,A)st.insert(a);
	rep(M){
		IN(x,y);
		st.erase(x);
		st.insert(y);
	}
	out(st);
}
