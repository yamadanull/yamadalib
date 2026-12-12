#include "../../template/template.hpp"

void yamada::solve()
{
	IN(S=STR,T=STR,U=STR);
	bool ans=0;
	rep(i,len(S))rep(j,len(T))if(S[i]==U[0]&&T[j]==U[1])ans=1;
	YesNo=ans;
}
