#include "../../template/template.hpp"

void yamada::solve()
{
	/* IN(N,K,ABC=TP(LL,LL,LL)*N); */
	i128 N,K; in(N,K);
	vc<tuple<i128,i128,i128>>ABC(N); in(ABC);
	auto cal=[&](i128 lim)->pair<i128,i128>{
		i128 n=0;
		i128 k=0;
		each(a,b,c,ABC){
			if(a>=lim)continue;
			i128 cnt=ceil(lim-a,c);
			amin(cnt,b);
			k+=(a+a+c*(cnt-1))*cnt/2;
			n+=cnt;
		}
		k+=n*n;
		return {n,k};
	};
	auto check=[&](i128 lim)->bool{ // lim円未満
		return cal(lim).se<=K;
	};
	i128 lim=bisect<i128>(1LL<<40,0,check);
	i128 limcnt_max=ABC|COUNT(a,b,c){return a<=lim&&(lim-a)%c==0&&(lim-a)/c<b;};
	auto[n,k]=cal(lim);
	auto dheck=[&](i128 limcnt)->bool{
		return (n+limcnt)*(n+limcnt)+limcnt*lim+k-n*n<=K;
	};
	i128 limcnt=bisect<i128>(limcnt_max,0,dheck);
	err(limcnt);
	out=n+limcnt;
}
