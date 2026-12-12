#include "../../template/template.hpp"

void yamada::solve()
{
	IN(N);
	auto A=mkiota(N);
	rotate(A.begin(),A.begin()+1,A.end());
	ll cnt=0;
	while(1){
		err(A,tog(cnt++,5));
		ll a=A[0];
		if(a==0)break;
		rotate(A.begin(),A.begin()+1,A.begin()+a+1);
	}
}
