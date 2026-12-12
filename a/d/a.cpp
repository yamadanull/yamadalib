#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N,S=STR);
	auto fn=S|MAP(c)->bool{return c=='L'||c=='R';}|rtov;
	ll ans=0;
	for(ll l=0,r=0;l<N;l=r){
		while(r<N&&fn[l]==fn[r])++r;
		rep(i,l+1,r){
			if(S[i]!=S[i-1])ans+=i-l;
		}
	}
	out=ans;
}
