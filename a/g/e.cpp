#include "../../template/multitest-template.hpp"

void yamada::solve()
{
	IN(N);
	rep(i,1,N+1)rep(j,i,N+1)rep(k,j,N+1){
		ll g=gcd(i,j);
		g=gcd(g,k);
		ll h=gcd(i+j,j+k);
		h=gcd(h,k+i);

		bool fn=lsb(i)==lsb(j)&&lsb(j)==lsb(k);
		bool gn=g==h;
		assert(fn^gn);
	}
}
