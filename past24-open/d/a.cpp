#include "../../template/template.hpp"

void yamada::solve()
{
	IN(H,W,S=STR*(3*H));
	rep(i,H){
		out=Iota(0,W)|MAP(j){
			ll cnt=0;
			rep(a,i*3,i*3+3)rep(b,j*3,j*3+3){
				cnt+=S[a][b]=='#';
			}
			return cnt>=5?'#':'.';
		}|rtos;
	}
}
