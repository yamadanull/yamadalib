#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N,M);
	set<pl>S;
	set<pl>T;
	rep(i,N+M){
		IN(a,b);
		(i<N?S:T).insert(mkp(a,b));
	}
	ll ans1=(*begin(T)).fi-(*begin(S)).fi;
	ll bns1=(*begin(T)).se-(*begin(S)).se;
	ll ans2=(*rbegin(T)).fi-(*rbegin(S)).fi;
	ll bns2=(*rbegin(T)).se-(*rbegin(S)).se;
	err(ans1,bns1,ans2,bns2);
	set<pl>U;
	each(a,b,S){
		U.insert(mkp(a+ans1,b+bns1));
		U.insert(mkp(a+ans2,b+bns2));
	}
	if(U!=T)DIE(-1);
	out(2);
	out(ans1,bns1);
	out(ans2,bns2);
}
