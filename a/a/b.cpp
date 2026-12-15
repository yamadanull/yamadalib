#include "../../template/template.hpp"

void yamada::solve()
{
	vc<str>A{"abc","def","a","aaa","a"};
	out=A|ranges::to<set>();
}
