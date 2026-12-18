/**
 * date    : 2026-12-19 05:15:55
 * author  : yamadanull
 * library : https://github.com/yamadanull/yamadalib/
 */

// ===== BEGIN INCLUDE: ../../template/template.hpp =====

#include <bits/stdc++.h>
#include <cassert>
using namespace std;

// ===== BEGIN INCLUDE: util.hpp =====
namespace yamada {
using ll = long long;
using i32 = int;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
using ld = long double;
template <typename T> using vc = vector<T>;
template <typename T> using vvc = vc<vc<T>>;
template <typename T> using vvvc = vc<vvc<T>>;
template <typename T> using vvvvc = vc<vvvc<T>>;
using vl = vector<long long>;
using vvl = vector<vl>;
using vvvl = vector<vvl>;
using vvvvl = vector<vvvl>;
template <typename T> using minpq = priority_queue<T, vector<T>, greater<T>>;
template <typename T> using maxpq = priority_queue<T, vector<T>, less<T>>;
using pl = pair<ll, ll>;
using vp = vector<pl>;
using vvp = vector<vp>;
using str = string;

template <typename T>
int len(const T &t) { return t.size(); }

vector<long long> range(long long L, long long R, long long D = 1) {
	assert(D);
	vector<long long> ans(max(0LL, R - L + abs(D) - 1) / abs(D));
	if (D < 0) swap(L, R);
	for (auto& a : ans) a = L, L += D;
	return ans;
}
vector<long long> range(long long R) { return range(0, R); }

constexpr int inf = 1001001001;
constexpr long long infLL = 4004004004004004004LL;

template <typename T, typename U>
inline bool amin(T &x, U y) { return (y < x) ? (x = y, true) : false; }
template <typename T, typename U>
inline bool amax(T &x, U y) { return (x < y) ? (x = y, true) : false; }

template <typename T, typename U>
pair<T, U> mkp(const T &t, const U &u) { return make_pair(t, u); }
template <typename... Args>
tuple<Args...> mkt(const Args&... args) { return make_tuple(args...); }

template <typename T>
int lb(const vector<T> &v, const T &a) { return ranges::lower_bound(v, a) - v.begin(); }
template <typename T>
int ub(const vector<T> &v, const T &a) { return ranges::upper_bound(v, a) - v.begin(); }

constexpr long long TEN(int n) {
	long long ret = 1, x = 10;
	for (; n; x *= x, n >>= 1) ret *= n & 1 ? x : 1;
	return ret;
}

template <typename T>
vector<T> mkrui(const vector<T> &v, const bool rev = false) {
	vector<T> ret(v.size() + 1);
	if (rev) {
		for (int i = (int)v.size() - 1; i >= 0; i--) ret[i] = v[i] + ret[i + 1];
	} else {
		for (int i = 0; i < (int)v.size(); i++) ret[i + 1] = ret[i] + v[i];
	}
	return ret;
};
template <typename T>
vector<T> mkuni(const vector<T> &v) {
	vector<T> ret(v);
	ranges::sort(ret);
	ret.erase(ranges::unique(ret).begin(), ret.end());
	return ret;
}
template <typename F>
vector<int> mkord(int N, const F &f) {
	vector<int> ord = views::iota(0, N) | ranges::to<vector>();
	ranges::sort(ord, f);
	return ord;
}
template <typename T>
vector<int> mkinv(const vector<T> &v) {
	vector<int> inv(ranges::max(v) + 1, -1);
	for (int i = 0; i < (int)v.size(); i++) inv[v[i]] = i;
	return inv;
}
vector<int> p_mrg(const vector<int> &f, const vector<int> &g) { // g o f
	return f | views::transform([&](auto a) { return g[a]; }) | ranges::to<vector>();
}
template <typename T> // f: old_idx -> new_idx
vector<T> p_shf(const vector<T>& A, const vector<int>& f, const bool inv = false) {
	int n = A.size();
	vector<T> ret(n);
	if (!inv) for (int i = 0; i < n; i++) ret[f[i]] = A[i];
	else for (int i = 0; i < n; i++) ret[i] = A[f[i]];
	return ret;
}

template <typename C>
bool nxp(C &v) { return ranges::next_permutation(v).found; }
template <typename F>
void nxp(int N, const F& f) {
	auto a = views::iota(0, N) | ranges::to<vector>();
	do { f(a); } while (nxp(a));
}

// i 要素目 : [0, A[i])
template <typename T, typename F>
void RangeProduct(const vector<T>& A, const F& f) {
	vector<T> cur;
	[&](this auto dfs, int i) -> void {
		if (i == (int)A.size()) { f(cur); return; }
		for (T j = 0; j < A[i]; j++) cur.emplace_back(j), dfs(i + 1), cur.pop_back();
	}(0);
}
// i 要素目 : [0, M)
template <typename F>
void RangeProduct(const int N, const int M, const F& f) { vector<int> A(N, M); RangeProduct(A, f); }

template <typename T, typename U>
vector<U> Digits(T a, const U &x, int siz = -1) {
	vector<U> ret;
	while (a > 0) ret.emplace_back(a % x), a /= x;
	if (siz >= 0) ret.resize(siz);
	return ret;
}

// F : function(void(T&)), mod を取る操作
// T : 整数型のときはオーバーフローに注意する
template <typename T>
T Power(T a, long long n, const T &I, const function<void(T &)> &f) {
	T res = I;
	for (; n; f(a = a * a), n >>= 1) if (n & 1) f(res = res * a);
	return res;
}
// T : 整数型のときはオーバーフローに注意する
template <typename T>
T Power(T a, long long n, const T &I = T{1}) {
	return Power(a, n, I, function<void(T &)>{[](T &) -> void {}});
}

template <typename T>
vector<T> Transpose(const vector<T> &A) {
	if (A.empty()) return {};
	return views::iota(0, (int)A[0].size()) | views::transform([&](auto j) {
		return A | views::transform([&](auto&& a) { return a[j]; }) | ranges::to<T>();
	}) | ranges::to<vector<T>>();
}

template <typename T>
vector<T> RotateGrid(const vector<T> &A) {
	if (A.empty()) return {};
	return views::iota(0, (int)A[0].size()) | views::transform([&](auto j) {
		return A | views::transform([&](auto&& a) { return a[j]; }) | ranges::to<T>();
	}) | views::reverse | ranges::to<vector<T>>();
}

template <integral T, typename F> // l < r でも l > r でも可能 // !f(l) && f(r) が必要
T bisect(T l, T r, F f) { while (abs(r - l) > 1) { T mid = (l + r) / 2; (f(mid) ? r : l) = mid; } return r; }
template <integral T, typename F> // 判定回数は上限を決め打ちした場合の高々２倍程度
T bisect(T l, F f) { T r = l + 1; while (!f(r)) r += r - l; return bisect(l, r, f); }
template <integral T, typename F> 
T bisect(F f) { return bisect(T(0), f); }
template <floating_point T, typename F>
T bisect(T l, T r, F f, int C = 100) { while (C--) { T mid = (l + r) / 2; (f(mid) ? r : l) = mid; } return l; }
template <floating_point T, typename F>
T bisect(T l, F f, int C = 100) { T r = l + 1; while (!f(r)) r += r - l; return bisect(l, r, f, C); }
template <floating_point T, typename F>
T bisect(F f, int C = 100) { return bisect(T(0), f, C); }

template <typename T0, typename T1, typename T2>
bool inLR(T0 L, T1 x, T2 R){ return L <= x && x < R; }

long long Isqrt(long long n) {
	if (n <= 0) return 0;
	long long x = sqrt(n);
	while ((x + 1) * (x + 1) <= n) x++;
	while (x * x > n) x--;
	return x;
}

template <typename T>
struct CumulativeSum {
	vector<T> S;
	CumulativeSum(const vector<T> &A) : S(A.size() + 1) {
		for (int i = 0; i < (int)A.size(); i++) S[i + 1] = S[i] + A[i];
	}
	T query(int l, int r) { return (l <= r ? S[r] - S[l] : T(0)); }
	T query() { return S.back(); }
	inline T operator()(int l, int r) { return query(l, r); }
	inline T operator()() { return query(); }
};

// 速度よりオーバーフロー対策優先
template <typename T>
T floor(T a, T b) { assert(b); if (b < 0) a = -a, b = -b; return a / b - (a % b < 0); }
template <typename T>
T under(T a, T b) { assert(b); if (b < 0) a = -a, b = -b; return a / b - (a % b <= 0); }
template <typename T>
T ceil (T a, T b) { assert(b); if (b < 0) a = -a, b = -b; return a / b + (a % b > 0); }
template <typename T>
T over (T a, T b) { assert(b); if (b < 0) a = -a, b = -b; return a / b + (a % b >= 0); }
template <typename T>
T modulo(T a, T b){ assert(b > 0); T c = a % b; return c < 0 ? c + b : c; }
template <typename T>
pair<T, T> divmod(T a, T b) { assert(b > 0); T q = a / b, r = a % b; if (r < 0) --q, r += b; return {q, r}; }

template <typename mint, int K = 1000>
string tof(const mint &a) {
	for (int deno = 1; deno <= K; deno++) {
		mint inv = ((mint)deno).inv();
		for (int nume = 0; nume <= K; nume++) {
			mint val = inv * nume;
			if (val == a) {
				if (deno == 1) return to_string(nume);
				return to_string(nume) + "/" + to_string(deno);
			}
			else if (-val == a) {
				if (deno == 1) return to_string(-nume);
				return to_string(-nume) + "/" + to_string(deno);
			}
		}
	}
	return "!NF"; // Not Found
}
template <typename mint>
constexpr auto Tof = views::transform(tof<mint, 1000>);

namespace AdaptorImpl{
template <class F = identity>
struct t_Fn {
	F f;
	template <typename T>
	friend constexpr auto operator|(T x, const t_Fn& c) { return c.f(x); }
	template <typename G>
	constexpr auto operator<<(G g) const { return t_Fn<G>{std::move(g)}; }
};
} // namespace AdaptorImpl
inline constexpr AdaptorImpl::t_Fn Fn{};

} // namespace yamada
// ===== END INCLUDE: util.hpp =====
// ===== BEGIN INCLUDE: bitop.hpp =====
namespace yamada {
__attribute__((target("popcnt"))) inline int popcnt(const u64 &a) {
	return __builtin_popcountll(a);
}
inline int lsb(const u64 &a) { return a ? __builtin_ctzll(a) : 64; }
inline int msb(const u64 &a) { return a ? 63 - __builtin_clzll(a) : -1; }
template <typename T>
inline int gbit(const T &a, int i) { return (a >> i) & 1; }
template <typename T>
inline void sbit(T &a, int i, bool b) { if (gbit(a, i) != b) a ^= T(1) << i; }
constexpr long long PW(int n) { return 1LL << n; }
constexpr long long MSK(int n) { return (1LL << n) - 1; }

string tog(int msk, int N) {
	return views::iota(0, N) | views::transform([&](auto i) {
		return msk >> i & 1 ? '#' : '.';
	}) | ranges::to<string>();
}
}  // namespace yamada
// ===== END INCLUDE: bitop.hpp =====
// ===== BEGIN INCLUDE: io.hpp =====
namespace yamada {

istream& operator>>(istream& is, __int128_t& x) {
	string S; is >> S;
	x = 0;
	bool f{};
	for (auto &c : S) { if (c == '-') { f = 1; continue; } x *= 10; x += c - '0'; }
	if (f) x = -x;
	return is;
}
istream& operator>>(istream& is, __uint128_t& x) {
	string S; is >> S;
	x = 0;
	for (auto &c : S) { x *= 10; x += c - '0'; }
	return is;
}
ostream& operator<<(ostream& os, __int128_t x) {
	if (x == 0) return os << 0;
	if (x < 0) os << '-', x = -x;
	string S;
	while (x) S.push_back('0' + x % 10), x /= 10;
	ranges::reverse(S);
	return os << S;
}
ostream& operator<<(ostream& os, __uint128_t x) {
	if (x == 0) return os << 0;
	string S;
	while (x) S.push_back('0' + x % 10), x /= 10;
	ranges::reverse(S);
	return os << S;
}

template <class T> // tuple / pair / array
concept TupleLike = requires { tuple_size<remove_cvref_t<T>>::value; };
template <class R> // vector / set / ranges::view など（set は入力不可）
concept ListLike = ranges::input_range<R> && !convertible_to<R, string_view> && !TupleLike<R>;

template <TupleLike T> ostream& operator<<(ostream&, const T&);
template <TupleLike T> istream& operator>>(istream&, T&&);
template <ListLike  R> ostream& operator<<(ostream&, const R&);
template <ListLike  R> istream& operator>>(istream&, R&&);

template <TupleLike T>
istream& operator>>(istream& is, T&& t) { apply([&](auto&... x) { (..., (is >> x)); }, t); return is; }
template <ListLike R>
istream& operator>>(istream& is, R&& a) { for (auto&& x : a) is >> x; return is; }
template <TupleLike T>
ostream& operator<<(ostream& os, const T& t) {
	bool f{};
	apply([&](const auto&... x) { (..., (os << (exchange(f, 1) ? " " : "") << x)); }, t);
	return os;
}
template <ListLike R>
ostream& operator<<(ostream& os, const R& a) {
	bool f{};
	for (const auto& x : a) os << (exchange(f, 1) ? " " : "") << x;
	return os;
}

template <class... T>
void in(T&&... x) { (cin >> ... >> x); }

struct IoSetupYamada {
	IoSetupYamada() {
		cin.tie(nullptr);
		ios::sync_with_stdio(false);
		cout << fixed << setprecision(15);
		cerr << fixed << setprecision(7);
	}
} iosetupyamada;


namespace IoImpl{
template <bool FLUSH = false>
struct t_out {
	template <class T>
	void operator=(const T& x) const {
		cout << x << "\n";
		if constexpr (FLUSH) cout.flush();
	}
	template <class... T>
	void operator()(const T&... x) const {
		bool f{};
		(..., (cout << (exchange(f, 1) ? " " : "") << x));
		cout << '\n';
		if constexpr (FLUSH) cout.flush();
	}
};
struct t_YESNO {
	bool operator= (const bool& b) const { cout << (b ? "YES\n" : "NO\n"); return b; }
	bool operator()(const bool& b) const { cout << (b ? "YES\n" : "NO\n"); return b; }
};
struct t_YesNo {
	bool operator= (const bool& b) const { cout << (b ? "Yes\n" : "No\n"); return b; }
	bool operator()(const bool& b) const { cout << (b ? "Yes\n" : "No\n"); return b; }
};
struct t_yesno {
	bool operator= (const bool& b) const { cout << (b ? "yes\n" : "no\n"); return b; }
	bool operator()(const bool& b) const { cout << (b ? "yes\n" : "no\n"); return b; }
};
} // namespace IoImpl

inline constexpr IoImpl::t_out<false> out{};
inline constexpr IoImpl::t_out<true> fout{};
inline constexpr IoImpl::t_YESNO YESNO{};
inline constexpr IoImpl::t_YesNo YesNo{};
inline constexpr IoImpl::t_yesno yesno{};


namespace DebugImpl {

void dump(const char&   t) { cerr << t; }
void dump(const string& t) { cerr << t; }
void dump(const bool&   t) { cerr << (t ? "true" : "false"); }
void dump(__int128_t    t) { cerr << t; }
void dump(__uint128_t   t) { cerr << t; }

template <integral T>
void dump(const T& t) {
	string res;
	if (t == yamada::inf) res = "inf";
	if constexpr (is_signed<T>::value) {
		if (t == -yamada::inf) res = "-inf";
	}
	if constexpr (sizeof(T) == 8) {
		if (t == yamada::infLL) res = "inf";
		if constexpr (is_signed<T>::value) {
			if (t == -yamada::infLL) res = "-inf";
		}
	}
	if (res.empty()) res = to_string(t);
	cerr << res;
}

template <typename T>
requires (!ListLike<T> && !TupleLike<T> && !integral<T>)
void dump(const T& t) { cerr << t; }

template <ListLike  R> void dump(const R&);
template <TupleLike T> void dump(const T&);

template <ListLike R>
void dump(const R& a) {
	bool f{};
	cerr << "[ ";
	for (const auto& x : a) { cerr << (exchange(f, 1) ? ", " : ""); dump(x); }
	cerr << " ]";
}

template <TupleLike T>
void dump(const T& t) {
	bool f{};
	apply([&](const auto&... x) { (..., (cerr << (exchange(f, 1) ? ", " : "( "), dump(x))); }, t);
	cerr << " )";
}

template <class... T>
void trace(const T&... x) {
	bool f{};
	(..., (cerr << (exchange(f, 1) ? ", " : " "), dump(x)));
	cerr << endl;
}

}  // namespace DebugImpl
}  // namespace yamada


#ifdef yamadaDebug
#define err(...) \
	do { \
		std::cerr << "## " << #__VA_ARGS__ << " = "; \
		yamada::DebugImpl::trace(__VA_ARGS__); \
	} while (0)
#else
#define err(...) (void(0))
#endif
// ===== END INCLUDE: io.hpp =====
// ===== BEGIN INCLUDE: io-extension.hpp =====
namespace yamada {
namespace ioImpl {

struct EVAL_TAG {};
template <class T> T read() { T x{}; cin >> x; return x; }
template <class F>
struct GEN {
	F f;
	auto operator()(long long i = 0) const { return f(i); }
	auto operator=(EVAL_TAG) const { return (*this)(); }

	template<class A>
	auto to(auto n) const {
		auto g = [p = *this, n](long long) {
			long long size;
			if constexpr (requires { n(); }) size = n();
			else size = n;
			A a;
			if constexpr (requires { a.reserve(size); }) a.reserve(size);
			for (long long i = 0; i < size; ++i) a.insert(a.end(), p(i));
			return a;
		};
		return GEN<decltype(g)>{g};
	}
	template<template<class...> class A>
	auto to(auto n) const {
		return to<decltype(ranges::to<A>(declval<vector<decltype((*this)())>>() | views::as_rvalue))>(n);
	}
	auto operator* (auto n) const { return to<vector>(n); }
	auto operator[](auto n) const { return to<vector>(n); }
	template<size_t N>
	auto array() const {
		return ioImpl::GEN{[p = *this](long long) {
			std::array<decltype(p()), N> a;
			if constexpr (N > 0) for (size_t i = 0; i < N; ++i) a[i] = p(i);
			return a;
		}};
	}
	auto operator-(auto d) const {
		return ioImpl::GEN{[p = *this, d](long long i) { return p(i) - d; }};
	}
	auto operator+(auto d) const {
		return ioImpl::GEN{[p = *this, d](long long i) { return p(i) + d; }};
	}
	auto operator--() const {
		return ioImpl::GEN{[p = *this](long long i) { return p(i) - 1; }};
	}
	auto operator++() const {
		return ioImpl::GEN{[p = *this](long long i) { return p(i) + 1; }};
	}
	auto operator~() {
		return ioImpl::GEN{[p = *this](long long i) {
			auto v = p(i);
			using T = ranges::range_value_t<decltype(v)>;
			return [&]<size_t... I>(index_sequence<I...>) {
				tuple<vector<tuple_element_t<I, T>>...> ans;
				((get<I>(ans).reserve(v.size())), ...);
				for (auto &x : v) ((get<I>(ans).push_back(get<I>(x))), ...);
				return ans;
			}(make_index_sequence<tuple_size_v<T>>{});
		}};
	}
};

template <class T>
const auto RD = GEN{[](long long) { return read<T>(); }};
[[maybe_unused]] const auto IDX = GEN{[](long long i) { return i; }};
[[maybe_unused]] const auto INT = RD<int>;
[[maybe_unused]] const auto LL  = RD<long long>;
[[maybe_unused]] const auto CHR = RD<char>;
[[maybe_unused]] const auto STR = RD<string>;
[[maybe_unused]] const auto DBL = RD<double>;
[[maybe_unused]] const auto LLD = RD<long double>;
auto PR(auto p, auto q) { return GEN{[=](ll i) { return pair{p(i), q(i)}; }}; } // PaiR
auto TP(auto... p) { return GEN{[=](long long i) { return tuple{p(i)...}; }}; } // TuPle

} // namespace ioImpl

using ioImpl::RD;
using ioImpl::IDX;
using ioImpl::INT;
using ioImpl::LL;
using ioImpl::CHR;
using ioImpl::STR;
using ioImpl::DBL;
using ioImpl::LLD;
using ioImpl::PR;
using ioImpl::TP;

}  // namespace yamada

#define IN(...) __VA_OPT__(IOIMPL_E3(IOIMPL_EACH(__VA_ARGS__)))
#define BIND(...) ([__VA_ARGS__])

#define IOIMPL_E0(...) __VA_ARGS__
#define IOIMPL_E1(...) IOIMPL_E0(IOIMPL_E0(IOIMPL_E0(__VA_ARGS__)))
#define IOIMPL_E2(...) IOIMPL_E1(IOIMPL_E1(IOIMPL_E1(__VA_ARGS__)))
#define IOIMPL_E3(...) IOIMPL_E2(IOIMPL_E2(IOIMPL_E2(__VA_ARGS__)))
#define IOIMPL_LP ()
#define IOIMPL_NEXT() IOIMPL_EACH
#define IOIMPL_EACH(e,...) IOIMPL_ITEM(e) __VA_OPT__(IOIMPL_NEXT IOIMPL_LP (__VA_ARGS__))
#define IOIMPL_ITEM(e) auto IOIMPL_NORMALIZE(e) = [] { \
	if constexpr (std::string_view{#e}.contains('=')) return yamada::ioImpl::EVAL_TAG{}; \
	else return yamada::ioImpl::LL(); \
}();

#define IOIMPL_PROBE(...) ~, 1,
#define IOIMPL_CHECK_N(_0, _1, ...) _1
#define IOIMPL_CHECK(...) IOIMPL_CHECK_N(__VA_ARGS__, 0)
#define IOIMPL_IS_PAREN(x) IOIMPL_CHECK(IOIMPL_PROBE x)

#define IOIMPL_UNPAREN(...) __VA_ARGS__
#define IOIMPL_STRIP_0(x) x
#define IOIMPL_STRIP_1(x) IOIMPL_UNPAREN x
#define IOIMPL_STRIP_IMPL(b,x) IOIMPL_STRIP_##b(x)
#define IOIMPL_STRIP(b,x) IOIMPL_STRIP_IMPL(b,x)
#define IOIMPL_NORMALIZE(x) IOIMPL_STRIP(IOIMPL_IS_PAREN(x),x)
// ===== END INCLUDE: io-extension.hpp =====
// ===== BEGIN INCLUDE: ranges.hpp =====
namespace yamada {
namespace AdaptorImpl {

template <class F = identity>
struct t_All : ranges::range_adaptor_closure<t_All<F>> {
	F f;
	constexpr t_All() requires default_initializable<F> = default;
	constexpr explicit t_All(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::all_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_All<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Any : ranges::range_adaptor_closure<t_Any<F>> {
	F f;
	constexpr t_Any() requires default_initializable<F> = default;
	constexpr explicit t_Any(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::any_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Any<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_BinarySearch : ranges::range_adaptor_closure<t_BinarySearch<T>> {
	T x;
	explicit t_BinarySearch(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::binary_search(forward<R>(r), x); }
};

template <class F = identity>
struct t_BSearch : ranges::range_adaptor_closure<t_BSearch<F>> {
	F f;
	constexpr t_BSearch() requires default_initializable<F> = default;
	constexpr explicit t_BSearch(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::partition_point(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return !invoke(f, forward<decltype(t)>(t));
			else return !apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_BSearch<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_Contains : ranges::range_adaptor_closure<t_Contains<T>> {
	T x;
	explicit t_Contains(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::contains(forward<R>(r), x); }
};

template <class T>
struct t_Count : ranges::range_adaptor_closure<t_Count<T>> {
	T x;
	explicit t_Count(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::count(forward<R>(r), x); }
};

template <class F = identity>
struct t_CountIf : ranges::range_adaptor_closure<t_CountIf<F>> {
	F f;
	constexpr t_CountIf() requires default_initializable<F> = default;
	constexpr explicit t_CountIf(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::count_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_CountIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Each : ranges::range_adaptor_closure<t_Each<F>> {
	F f;
	constexpr t_Each() requires default_initializable<F> = default;
	constexpr explicit t_Each(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::for_each(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Each<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_Find : ranges::range_adaptor_closure<t_Find<T>> {
	T x;
	explicit t_Find(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const { return ranges::find(forward<R>(r), x); }
};

template <class F = identity>
struct t_FindIf : ranges::range_adaptor_closure<t_FindIf<F>> {
	F f;
	constexpr t_FindIf() requires default_initializable<F> = default;
	constexpr explicit t_FindIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		return ranges::find_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_FindIf<decay_t<G>>(forward<G>(g)); }
};

struct t_IsSorted : ranges::range_adaptor_closure<t_IsSorted> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted(forward<R>(r)); }
};

struct t_IsSortedUntil : ranges::range_adaptor_closure<t_IsSortedUntil> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted_until(forward<R>(r)); }
};

struct t_Len : ranges::range_adaptor_closure<t_Len> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::size(forward<R>(r)); }
};

template <class F = identity>
struct t_Max : ranges::range_adaptor_closure<t_Max<F>> {
	F f;
	constexpr t_Max() requires default_initializable<F> = default;
	constexpr explicit t_Max(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::max(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Max<decay_t<G>>(forward<G>(g)); }
};

template <class F = ranges::less>
struct t_MaxElement : ranges::range_adaptor_closure<t_MaxElement<F>> {
	F f;
	constexpr t_MaxElement() requires default_initializable<F> = default;
	constexpr explicit t_MaxElement(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::max_element(forward<R>(r), f); }
	template <class G>
	auto operator<<(G&& g) const { return t_MaxElement<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Min : ranges::range_adaptor_closure<t_Min<F>> {
	F f;
	constexpr t_Min() requires default_initializable<F> = default;
	constexpr explicit t_Min(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::min(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Min<decay_t<G>>(forward<G>(g)); }
};

template <class F = ranges::less>
struct t_MinElement : ranges::range_adaptor_closure<t_MinElement<F>> {
	F f;
	constexpr t_MinElement() requires default_initializable<F> = default;
	constexpr explicit t_MinElement(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::min_element(forward<R>(r), f); }
	template <class G>
	auto operator<<(G&& g) const { return t_MinElement<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct t_rFind : ranges::range_adaptor_closure<t_rFind<T>> {
	T x;
	explicit t_rFind(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const { return ranges::find_last(forward<R>(r), x); }
};

template <class F = identity>
struct t_rFindIf : ranges::range_adaptor_closure<t_rFindIf<F>> {
	F f;
	constexpr t_rFindIf() requires default_initializable<F> = default;
	constexpr explicit t_rFindIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		return ranges::find_last_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_rFindIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct t_Sum : ranges::range_adaptor_closure<t_Sum<F>> {
	F f;
	constexpr t_Sum() requires default_initializable<F> = default;
	constexpr explicit t_Sum(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto v = views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::fold_left(v, ranges::range_value_t<decltype(v)>{}, plus<>{});
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Sum<decay_t<G>>(forward<G>(g)); }
};

} // namespace AdaptorImpl

template <class T> auto BinarySearch(T x) { return AdaptorImpl::t_BinarySearch(x); }
template <class T> auto Contains(T x) { return AdaptorImpl::t_Contains(x); }
template <class T> auto Count(T x) { return AdaptorImpl::t_Count(x); }
template <class T> auto Find(T x) { return AdaptorImpl::t_Find(x); }
template <class T> auto rFind(T x) { return AdaptorImpl::t_rFind(x); }
inline constexpr AdaptorImpl::t_All All{};
inline constexpr AdaptorImpl::t_Any Any{};
inline constexpr AdaptorImpl::t_BSearch BSearch{};
inline constexpr AdaptorImpl::t_CountIf CountIf{};
inline constexpr AdaptorImpl::t_Each Each{};
inline constexpr AdaptorImpl::t_FindIf FindIf{};
inline constexpr AdaptorImpl::t_IsSorted IsSorted{};
inline constexpr AdaptorImpl::t_IsSortedUntil IsSortedUntil{};
inline constexpr AdaptorImpl::t_Len Len{};
inline constexpr AdaptorImpl::t_Max Max{};
inline constexpr AdaptorImpl::t_MaxElement MaxElement{};
inline constexpr AdaptorImpl::t_Min Min{};
inline constexpr AdaptorImpl::t_MinElement MinElement{};
inline constexpr AdaptorImpl::t_rFindIf rFindIf{};
inline constexpr AdaptorImpl::t_Sum Sum{};
constexpr auto Ofs(const int K = 1) { return views::transform(bind(plus(), placeholders::_1, K)); }

constexpr auto Fill = ranges::fill;
constexpr auto Rotate = ranges::rotate;
constexpr auto Reverse = ranges::reverse;
constexpr auto Sort = ranges::sort;

constexpr auto rtov = ranges::to<vector>();
constexpr auto rtos = ranges::to<string>();

constexpr auto Fold = ranges::fold_left;
constexpr auto rFold = ranges::fold_right;

} // namespace yamada
// ===== END INCLUDE: ranges.hpp =====
// ===== BEGIN INCLUDE: views.hpp =====
namespace yamada {
namespace AdaptorImpl {

struct t_ChunkBy {
	template <class F>
	auto operator<<(F&& f) const { return views::chunk_by(f); }
};

struct t_DropWhile {
	template<class F>
	auto operator<<(F&& f) const {
		return views::drop_while([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct t_Filter {
	template<class F>
	auto operator<<(F&& f) const {
		return views::filter([f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct t_Map {
	template<class F>
	auto operator<<(F&& f) const {
		return views::transform([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

template <class T>
struct v_Permutation : ranges::view_interface<v_Permutation<T>> {
	vector<T> A;
	explicit v_Permutation(vector<T> A) : A(move(A)) {}
	struct iterator {
		v_Permutation* p;
		vector<int> I;
		bool done = false;
		using iterator_concept = input_iterator_tag;
		using value_type = vector<T>;
		using difference_type = ptrdiff_t;
		iterator() = default;
		explicit iterator(v_Permutation* p) : p(p), I(p->A.size()) { iota(I.begin(), I.end(), 0); }
		value_type operator*() const {
			return I | views::transform([&](int i) { return p->A[i]; }) | ranges::to<value_type>();
		}
		iterator& operator++() {
			if (!next_permutation(I.begin(), I.end())) done = true;
			return *this;
		}
		void operator++(int) { ++*this; }
		friend bool operator==(const iterator& it, default_sentinel_t) { return it.done; }
	};
	iterator begin() { return iterator(this); }
	default_sentinel_t end() const { return {}; }
};

struct t_Permutation : ranges::range_adaptor_closure<t_Permutation> {
	template <ranges::input_range R>
	requires copy_constructible<ranges::range_value_t<R>>
	auto operator()(R&& r) const {
		using T = ranges::range_value_t<R>;
		return v_Permutation<T>(r | ranges::to<vector<T>>());
	}
};

struct t_Slice : ranges::range_adaptor_closure<t_Slice> {
	long long a, b;
	explicit t_Slice(long long a, long long b) : a(a), b(b) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return forward<R>(r) | views::take(b) | views::drop(a); }
};

template <class F = ranges::less>
struct t_Sorted : ranges::range_adaptor_closure<t_Sorted<F>> {
	F f;
	constexpr t_Sorted() requires default_initializable<F> = default;
	constexpr explicit t_Sorted(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto ans = views::all(r) | ranges::to<vector>();
		ranges::sort(ans, f);
		return ans;
	}
	template <class G>
	auto operator<<(G&& g) const { return t_Sorted<decay_t<G>>(forward<G>(g)); }
};

struct t_TakeWhile{
	template<class F>
	auto operator<<(F&& f) const {
		return views::take_while([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};

struct t_Uniqued : ranges::range_adaptor_closure<t_Uniqued> {
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto ans = views::all(r) | ranges::to<vector>();
		ranges::sort(ans);
		ans.erase(ranges::unique(ans).begin(), ans.end());
		return ans;
	}
};

} // namespace AdaptorImpl
auto Slice(long long x, long long y) { return AdaptorImpl::t_Slice(x, y); }

inline constexpr AdaptorImpl::t_ChunkBy ChunkBy{};
inline constexpr AdaptorImpl::t_DropWhile DropWhile{};
inline constexpr AdaptorImpl::t_Filter Filter{};
inline constexpr AdaptorImpl::t_Map Map{};
inline constexpr AdaptorImpl::t_Permutation Permutation{};
inline constexpr AdaptorImpl::t_Sorted Sorted{};
inline constexpr AdaptorImpl::t_TakeWhile TakeWhile{};
inline constexpr AdaptorImpl::t_Uniqued Uniqued{};

template <int K>
constexpr auto Adjacent = views::adjacent<K>;
constexpr auto Chunk = views::chunk;
constexpr auto Drop = views::drop;
constexpr auto Enumerate = views::enumerate;
constexpr auto Iota = views::iota;
constexpr auto Join = views::join;
constexpr auto Product = views::cartesian_product;
constexpr auto Reversed = views::reverse;
constexpr auto RLE = views::chunk_by(ranges::equal_to{});
constexpr auto Slide = views::slide;
constexpr auto Stride = views::stride;
constexpr auto Take = views::take;
constexpr auto Zip = views::zip;

} // namespace yamada
// ===== END INCLUDE: views.hpp =====
// ===== BEGIN INCLUDE: macro.hpp =====
#define OVERLOAD3(a, b, c, d, ...) d
#define OVERLOAD4(a, b, c, d, e, ...) e
#define OVERLOAD5(a, b, c, d, e, f, ...) f
#define OVERLOAD6(a, b, c, d, e, f, g, ...) g
#define OVERLOAD7(a, b, c, d, e, f, g, h, ...) h

#define FN(x) Fn << [&](auto&& x)

#define ALL1(x) All << [&](auto&& x)
#define ALL2(x, y) All << [&](auto&& x, auto&& y)
#define ALL3(x, y, z) All << [&](auto&& x, auto&& y, auto&& z)
#define ALL4(x, y, z, u) All << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define ALL5(x, y, z, u, v) All << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define ALL6(x, y, z, u, v, w) All << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define ALL(...) OVERLOAD6(__VA_ARGS__, ALL6, ALL5, ALL4, ALL3, ALL2, ALL1)(__VA_ARGS__)

#define ANY1(x) Any << [&](auto&& x)
#define ANY2(x, y) Any << [&](auto&& x, auto&& y)
#define ANY3(x, y, z) Any << [&](auto&& x, auto&& y, auto&& z)
#define ANY4(x, y, z, u) Any << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define ANY5(x, y, z, u, v) Any << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define ANY6(x, y, z, u, v, w) Any << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define ANY(...) OVERLOAD6(__VA_ARGS__, ANY6, ANY5, ANY4, ANY3, ANY2, ANY1)(__VA_ARGS__)

#define BSC1(x) BSearch << [&](auto&& x)
#define BSC2(x, y) BSearch << [&](auto&& x, auto&& y)
#define BSC3(x, y, z) BSearch << [&](auto&& x, auto&& y, auto&& z)
#define BSC4(x, y, z, u) BSearch << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define BSC5(x, y, z, u, v) BSearch << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define BSC6(x, y, z, u, v, w) BSearch << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define BSC(...) OVERLOAD6(__VA_ARGS__, BSC6, BSC5, BSC4, BSC3, BSC2, BSC1)(__VA_ARGS__)

#define COUNT1(x) CountIf << [&](auto&& x)
#define COUNT2(x, y) CountIf << [&](auto&& x, auto&& y)
#define COUNT3(x, y, z) CountIf << [&](auto&& x, auto&& y, auto&& z)
#define COUNT4(x, y, z, u) CountIf << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define COUNT5(x, y, z, u, v) CountIf << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define COUNT6(x, y, z, u, v, w) CountIf << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define COUNT(...) OVERLOAD6(__VA_ARGS__, COUNT6, COUNT5, COUNT4, COUNT3, COUNT2, COUNT1)(__VA_ARGS__)

#define DROP1(x) DropWhile << [&](auto&& x)
#define DROP2(x, y) DropWhile << [&](auto&& x, auto&& y)
#define DROP3(x, y, z) DropWhile << [&](auto&& x, auto&& y, auto&& z)
#define DROP4(x, y, z, u) DropWhile << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define DROP5(x, y, z, u, v) DropWhile << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define DROP6(x, y, z, u, v, w) DropWhile << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define DROP(...) OVERLOAD6(__VA_ARGS__, DROP6, DROP5, DROP4, DROP3, DROP2, DROP1)(__VA_ARGS__)

#define EACH1(x) Each << [&](auto&& x)
#define EACH2(x, y) Each << [&](auto&& x, auto&& y)
#define EACH3(x, y, z) Each << [&](auto&& x, auto&& y, auto&& z)
#define EACH4(x, y, z, u) Each << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define EACH5(x, y, z, u, v) Each << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define EACH6(x, y, z, u, v, w) Each << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define EACH(...) OVERLOAD6(__VA_ARGS__, EACH6, EACH5, EACH4, EACH3, EACH2, EACH1)(__VA_ARGS__)

#define FILTER1(x) Filter << [&](auto&& x)
#define FILTER2(x, y) Filter << [&](auto&& x, auto&& y)
#define FILTER3(x, y, z) Filter << [&](auto&& x, auto&& y, auto&& z)
#define FILTER4(x, y, z, u) Filter << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define FILTER5(x, y, z, u, v) Filter << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define FILTER6(x, y, z, u, v, w) Filter << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define FILTER(...) OVERLOAD6(__VA_ARGS__, FILTER6, FILTER5, FILTER4, FILTER3, FILTER2, FILTER1)(__VA_ARGS__)

#define FIND1(x) FindIf << [&](auto&& x)
#define FIND2(x, y) FindIf << [&](auto&& x, auto&& y)
#define FIND3(x, y, z) FindIf << [&](auto&& x, auto&& y, auto&& z)
#define FIND4(x, y, z, u) FindIf << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define FIND5(x, y, z, u, v) FindIf << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define FIND6(x, y, z, u, v, w) FindIf << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define FIND(...) OVERLOAD6(__VA_ARGS__, FIND6, FIND5, FIND4, FIND3, FIND2, FIND1)(__VA_ARGS__)

#define MAP1(x) Map << [&](auto&& x)
#define MAP2(x, y) Map << [&](auto&& x, auto&& y)
#define MAP3(x, y, z) Map << [&](auto&& x, auto&& y, auto&& z)
#define MAP4(x, y, z, u) Map << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define MAP5(x, y, z, u, v) Map << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define MAP6(x, y, z, u, v, w) Map << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define MAP(...) OVERLOAD6(__VA_ARGS__, MAP6, MAP5, MAP4, MAP3, MAP2, MAP1)(__VA_ARGS__)

#define MAX1(x) Max << [&](auto&& x)
#define MAX2(x, y) Max << [&](auto&& x, auto&& y)
#define MAX3(x, y, z) Max << [&](auto&& x, auto&& y, auto&& z)
#define MAX4(x, y, z, u) Max << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define MAX5(x, y, z, u, v) Max << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define MAX6(x, y, z, u, v, w) Max << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define MAX(...) OVERLOAD6(__VA_ARGS__, MAX6, MAX5, MAX4, MAX3, MAX2, MAX1)(__VA_ARGS__)

#define MIN1(x) Min << [&](auto&& x)
#define MIN2(x, y) Min << [&](auto&& x, auto&& y)
#define MIN3(x, y, z) Min << [&](auto&& x, auto&& y, auto&& z)
#define MIN4(x, y, z, u) Min << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define MIN5(x, y, z, u, v) Min << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define MIN6(x, y, z, u, v, w) Min << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define MIN(...) OVERLOAD6(__VA_ARGS__, MIN6, MIN5, MIN4, MIN3, MIN2, MIN1)(__VA_ARGS__)

#define RFIND1(x) rFindIf << [&](auto&& x)
#define RFIND2(x, y) rFindIf << [&](auto&& x, auto&& y)
#define RFIND3(x, y, z) rFindIf << [&](auto&& x, auto&& y, auto&& z)
#define RFIND4(x, y, z, u) rFindIf << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define RFIND5(x, y, z, u, v) rFindIf << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define RFIND6(x, y, z, u, v, w) rFindIf << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define RFIND(...) OVERLOAD6(__VA_ARGS__, RFIND6, RFIND5, RFIND4, RFIND3, RFIND2, RFIND1)(__VA_ARGS__)

#define SUM1(x) Sum << [&](auto&& x)
#define SUM2(x, y) Sum << [&](auto&& x, auto&& y)
#define SUM3(x, y, z) Sum << [&](auto&& x, auto&& y, auto&& z)
#define SUM4(x, y, z, u) Sum << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define SUM5(x, y, z, u, v) Sum << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define SUM6(x, y, z, u, v, w) Sum << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define SUM(...) OVERLOAD6(__VA_ARGS__, SUM6, SUM5, SUM4, SUM3, SUM2, SUM1)(__VA_ARGS__)

#define TAKE1(x) TakeWhile << [&](auto&& x)
#define TAKE2(x, y) TakeWhile << [&](auto&& x, auto&& y)
#define TAKE3(x, y, z) TakeWhile << [&](auto&& x, auto&& y, auto&& z)
#define TAKE4(x, y, z, u) TakeWhile << [&](auto&& x, auto&& y, auto&& z, auto&& u)
#define TAKE5(x, y, z, u, v) TakeWhile << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v)
#define TAKE6(x, y, z, u, v, w) TakeWhile << [&](auto&& x, auto&& y, auto&& z, auto&& u, auto&& v, auto&& w)
#define TAKE(...) OVERLOAD6(__VA_ARGS__, TAKE6, TAKE5, TAKE4, TAKE3, TAKE2, TAKE1)(__VA_ARGS__)

#define MAXIT(a, b) MaxElement << [&](auto&& a, auto&& b)
#define MINIT(a, b) MinElement << [&](auto&& a, auto&& b)
#define SORTED(a, b) Sorted << [&](auto&& a, auto&& b)
#define CHUNK(a, b) ChunkBy << [&](auto&& a, auto&& b)

#define FORE1(x, v) for (auto&& x : v)
#define FORE2(x, y, v) for (auto&& [x, y] : v)
#define FORE3(x, y, z, v) for (auto&& [x, y, z] : v)
#define FORE4(x, y, z, u, v) for (auto&& [x, y, z, u] : v)
#define FORE5(x, y, z, t, u, v) for (auto&& [x, y, z, t, u] : v)
#define FORE6(x, y, z, s, t, u, v) for (auto&& [x, y, z, s, t, u] : v)
#define each(...) OVERLOAD7(__VA_ARGS__, FORE6, FORE5, FORE4, FORE3, FORE2, FORE1)(__VA_ARGS__)

#define FOR1(a) for (long long _ = 0; _ < (long long)(a); ++_)
#define FOR2(i, a) for (long long i = 0; i < (long long)(a); ++i)
#define FOR3(i, a, b) for (long long i = a; i < (long long)(b); ++i)
#define FOR4(i, a, b, c) for (long long i = a; i < (long long)(b); i += c)
#define rep(...) OVERLOAD4(__VA_ARGS__, FOR4, FOR3, FOR2, FOR1)(__VA_ARGS__)

#define FOR_R1(a) for (long long i = (long long)(a)-1; i >= 0LL; --i)
#define FOR_R2(i, a) for (long long i = (long long)(a)-1; i >= 0LL; --i)
#define FOR_R3(i, a, b) for (long long i = (long long)(b)-1; i >= (long long)(a); --i)
#define repr(...) OVERLOAD3(__VA_ARGS__, FOR_R3, FOR_R2, FOR_R1)(__VA_ARGS__)

#define eb emplace_back
#define pb push_back
#define fi first
#define se second

#define VV(type, name, h, ...) \
	vector<vector<type>> name(h, vector<type>(__VA_ARGS__))
#define VVV(type, name, h, w, ...) \
	vector<vector<vector<type>>> name( \
			h, vector<vector<type>>(w, vector<type>(__VA_ARGS__)))
#define VVVV(type, name, a, b, c, ...) \
	vector<vector<vector<vector<type>>>> name( \
			a, vector<vector<vector<type>>>( \
				b, vector<vector<type>>(c, vector<type>(__VA_ARGS__))))

#define DIE(...) do { yamada::out(__VA_ARGS__); return; } while (0)
// ===== END INCLUDE: macro.hpp =====

namespace yamada { void solve(); }
int main() { yamada::solve(); }
// ===== END INCLUDE: ../../template/template.hpp =====
// ===== BEGIN INCLUDE: ../../segment-tree/lazy-segment-tree-utility.hpp =====

// ===== BEGIN INCLUDE: ../monoid/add-max.hpp =====

// ===== BEGIN INCLUDE: add.hpp =====

namespace MONOID {

template <typename E>
struct Add {
	using value_type = E;
	static constexpr value_type O(const value_type& x, const value_type& y) noexcept { return x + y; }
	static constexpr value_type inverse(const value_type &x) noexcept { return -x; }
	static constexpr value_type power(const value_type& x, long long n) noexcept { return value_type(n) * x; }
	static constexpr value_type I() { return value_type(0); }
	static constexpr bool COMMUTATIVE = true;
};

} // namespace monoid
// ===== END INCLUDE: add.hpp =====
// ===== BEGIN INCLUDE: max.hpp =====

#include <algorithm>
#include <limits>

namespace MONOID {

template <typename E, E MNF = std::numeric_limits<E>::min()>
struct Max {
	using value_type = E;
	static constexpr value_type O(const value_type& x, const value_type& y) { return std::max(x, y); }
	static constexpr value_type I() { return MNF; }
	static constexpr bool COMMUTATIVE = true;
};

} // namespace monoid
// ===== END INCLUDE: max.hpp =====

namespace ACTED_MONOID {

template <typename E, E MNF = std::numeric_limits<E>::min()>
struct Add_Max {
	using Monoid_X = MONOID::Max<E, MNF>;
	using Monoid_A = MONOID::Add<E>;
	using X = typename Monoid_X::value_type; // E
	using A = typename Monoid_A::value_type; // E
	static constexpr X O(const X& x, const A& a, const long long) {
		return x == MNF ? x : x + a;
	}
};

} // namespace ACTED_MONOID

// ===== END INCLUDE: ../monoid/add-max.hpp =====
// ===== BEGIN INCLUDE: ../monoid/add-min.hpp =====

// ===== BEGIN INCLUDE: min.hpp =====

#include <algorithm>
#include <limits>

namespace MONOID {

template <typename E, E INF = std::numeric_limits<E>::max()>
struct Min {
	using value_type = E;
	static constexpr value_type O(const value_type& x, const value_type& y) { return std::min(x, y); }
	static constexpr value_type I() { return INF; }
	static constexpr bool COMMUTATIVE = true;
};

} // namespace monoid
// ===== END INCLUDE: min.hpp =====

namespace ACTED_MONOID {

template <typename E, E INF = std::numeric_limits<E>::max()>
struct Add_Min {
	using Monoid_X = MONOID::Min<E, INF>;
	using Monoid_A = MONOID::Add<E>;
	using X = typename Monoid_X::value_type; // E
	using A = typename Monoid_A::value_type; // E
	static constexpr X O(const X& x, const A& a, const long long) { return x + a; }
};

} // namespace ACTED_MONOID

// ===== END INCLUDE: ../monoid/add-min.hpp =====
// ===== BEGIN INCLUDE: ../monoid/add-sum.hpp =====


namespace ACTED_MONOID {

template <typename E>
struct Add_Sum {
	using Monoid_X = MONOID::Add<E>;
	using Monoid_A = MONOID::Add<E>;
	using X = typename Monoid_X::value_type; // E
	using A = typename Monoid_A::value_type; // E
	static constexpr X O(const X& x, const A& a, const long long &size) {
		return x + a * E(size);
	}
};

} // namespace ACTED_MONOID

// ===== END INCLUDE: ../monoid/add-sum.hpp =====
// ===== BEGIN INCLUDE: ../monoid/update-max.hpp =====

// ===== BEGIN INCLUDE: update.hpp =====

#include <optional>

namespace MONOID {

template <typename T>
struct Update {
	using value_type = std::optional<T>;
	static constexpr value_type O(const value_type& x, const value_type& y) { return y.has_value() ? y : x; }
	static constexpr value_type I() { return std::nullopt; }
	static constexpr bool COMMUTATIVE = false;
};

} // namespace monoid
// ===== END INCLUDE: update.hpp =====

namespace ACTED_MONOID {

template <typename E, E MNF = std::numeric_limits<E>::min()>
struct Update_Max {
	using Monoid_X = MONOID::Max<E, MNF>;
	using Monoid_A = MONOID::Update<E>;
	using X = typename Monoid_X::value_type; // E
	using A = typename Monoid_A::value_type; // optional<E>
	static constexpr X O(const X& x, A& a, const long long) {
		return a.has_value() ? a.value() : x;
	}
};

} // namespace ACTED_MONOID

// ===== END INCLUDE: ../monoid/update-max.hpp =====
// ===== BEGIN INCLUDE: ../monoid/update-min.hpp =====


namespace ACTED_MONOID {

template <typename E, E INF = std::numeric_limits<E>::max()>
struct Update_Min {
	using Monoid_X = MONOID::Min<E, INF>;
	using Monoid_A = MONOID::Update<E>;
	using X = typename Monoid_X::value_type; // E
	using A = typename Monoid_A::value_type; // optional<E>
	static constexpr X O(const X& x, const A& a, const long long) {
		return a.has_value() ? a.value() : x;
	}
};

} // namespace ACTED_MONOID

// ===== END INCLUDE: ../monoid/update-min.hpp =====
// ===== BEGIN INCLUDE: ../monoid/update-sum.hpp =====


namespace ACTED_MONOID {

template <typename E>
struct Update_Sum {
	using Monoid_X = MONOID::Add<E>;
	using Monoid_A = MONOID::Update<E>;
	using X = typename Monoid_X::value_type; // E
	using A = typename Monoid_A::value_type; // optional<E>
	static constexpr X O(const X& x, const A& a, const long long &size) {
		return a.has_value() ? a.value() * E(size) : x;
	}
};

} // namespace ACTED_MONOID

// ===== END INCLUDE: ../monoid/update-sum.hpp =====
// ===== BEGIN INCLUDE: ../monoid/generate-monoid.hpp =====

template <typename T, T (*op)(T, T), T (*ti)(), bool COMMUTATIVE = 0>
struct MyMonoid {
	using value_type = T;
	static constexpr value_type O(const value_type& x, const value_type& y) { return op(x, y); }
	static constexpr value_type I() { return ti(); }
};

// h(f, g)(x) : g(f(x))
template <typename T, typename E, T (*f)(T, T), T (*g)(T, E, long long), E (*h)(E, E), T (*ti)(), E (*ei)(), bool X_COM = 0, bool A_COM = 0>
struct MyActedMonoid {
	using Monoid_X = MyMonoid<T, f, ti, X_COM>;
	using Monoid_A = MyMonoid<E, h, ei, A_COM>;
	using X = typename Monoid_X::value_type; // T
	using A = typename Monoid_A::value_type; // E
	static constexpr X O(const X& x, const A& a, const long long &size) { return g(x, a, size); }
};

// ===== END INCLUDE: ../monoid/generate-monoid.hpp =====
// ===== BEGIN INCLUDE: segment-tree.hpp =====
#include <algorithm>
#include <cassert>
#include <vector>

template <typename Monoid>
struct SegmentTree {
	using X = typename Monoid::value_type;
	std::vector<X> dat;
	int N, LOG, size;

	SegmentTree() {}
	SegmentTree(int N) { build(N); }
	template <typename F>
	SegmentTree(int N, F init) { build(N, init); }
	template <std::ranges::input_range R>
	SegmentTree(const R& v) { build(v); }

	void build(int m) {
		build(m, [](int i) -> X { return Monoid::I(); });
	}
	template <std::ranges::input_range R>
	void build(const R& v) {
		build(v.size(), [&](int i) -> X { return v[i]; });
	}
	template <typename F>
	void build(int m, F init) {
		N = m, LOG = 1;
		while ((1 << LOG) < N) ++LOG;
		size = 1 << LOG;
		dat.assign(size << 1, Monoid::I());
		for (int i = 0; i < N; i++) dat[size + i] = init(i);
		for (int i = size - 1; i >= 1; i--) update(i);
	}

	X get(int i) const { return dat[size + i]; }
	std::vector<X> get() const { return {dat.begin() + size, dat.begin() + size + N}; }

	void update(int i) { dat[i] = Monoid::O(dat[2 * i], dat[2 * i + 1]); }
	void set(int i, const X x) {
		assert(i < N);
		dat[i += size] = x;
		while (i >>= 1) update(i);
	}

	void multiply(int i, const X x) {
		assert(i < N);
		i += size;
		dat[i] = Monoid::O(dat[i], x);
		while (i >>= 1) update(i);
	}

	X prod(int L, int R) const {
		assert(0 <= L && L <= R && R <= N);
		X vl = Monoid::I(), vr = Monoid::I();
		L += size, R += size;
		while (L < R) {
			if (L & 1) vl = Monoid::O(vl, dat[L++]);
			if (R & 1) vr = Monoid::O(dat[--R], vr);
			L >>= 1, R >>= 1;
		}
		return Monoid::O(vl, vr);
	}

	std::vector<int> prod_ids(int L, int R) const {
		assert(0 <= L && L <= R && R <= N);
		std::vector<int> I, J;
		L += size, R += size;
		while (L < R) {
			if (L & 1) I.emplace_back(L++);
			if (R & 1) J.emplace_back(--R);
			L >>= 1, R >>= 1;
		}
		std::ranges::reverse(J);
		I.resize(I.size() + J.size());
		for (int j = 0; j < (int)J.size(); j++) I[(int)I.size() - (int)J.size() + j] = J[j];
		return I;
	}

	X prod() const { return dat[1]; }
	template <typename... Args>
	X operator()(Args... args) { return prod(args...); }
	template <typename... Args>
	X operator[](Args... args) { return get(args...); }

	template <typename F>
	int max_right(int L, F check) const {
		assert(0 <= L && L <= N && check(Monoid::I()));
		if (L == N) return N;
		L += size;
		X sm = Monoid::I();
		do {
			while (L % 2 == 0) L >>= 1;
			if (!check(Monoid::O(sm, dat[L]))) {
				while (L < size) {
					L = 2 * L;
					if (check(Monoid::O(sm, dat[L]))) {
						sm = Monoid::O(sm, dat[L++]);
					}
				}
				return L - size;
			}
			sm = Monoid::O(sm, dat[L++]);
		} while ((L & -L) != L);
		return N;
	}

	template <typename F>
	int min_left(int R, F check) const {
		assert(0 <= R && R <= N && check(Monoid::I()));
		if (R == 0) return 0;
		R += size;
		X sm = Monoid::I();
		do {
			--R;
			while (R > 1 && (R % 2)) R >>= 1;
			if (!check(Monoid::O(dat[R], sm))) {
				while (R < size) {
					R = 2 * R + 1;
					if (check(Monoid::O(dat[R], sm))) {
						sm = Monoid::O(dat[R--], sm);
					}
				}
				return R + 1 - size;
			}
			sm = Monoid::O(dat[R], sm);
		} while ((R & -R) != R);
		return 0;
	}

	// prod_{l<=i<r} A[i xor x]
	X xor_prod(int l, int r, int xor_val) const {
		static_assert(Monoid::COMMUTATIVE);
		X x = Monoid::I();
		for (int k = 0; k < LOG + 1; ++k) {
			if (l >= r) break;
			if (l & 1) {
				x = Monoid::O(x, dat[(size >> k) + ((l++) ^ xor_val)]);
			}
			if (r & 1) {
				x = Monoid::O(x, dat[(size >> k) + ((--r) ^ xor_val)]);
			}
			l /= 2, r /= 2, xor_val /= 2;
		}
		return x;
	}
};
// ===== END INCLUDE: segment-tree.hpp =====
// ===== BEGIN INCLUDE: lazy-segment-tree.hpp =====
#include <vector>
#include <cassert>

template <typename ActedMonoid>
struct LazySegmentTree {
	using MX = typename ActedMonoid::Monoid_X;
	using MA = typename ActedMonoid::Monoid_A;
	using X = typename MX::value_type;
	using A = typename MA::value_type;
	int N, LOG, size;
	std::vector<X> dat;
	std::vector<A> laz;
	std::vector<bool> has_laz;

	LazySegmentTree() {}
	LazySegmentTree(int N) { build(N); }
	template <typename F>
	LazySegmentTree(int N, F init) { build(N, init); }
	template <std::ranges::input_range R>
	LazySegmentTree(const R& v) { build(v); }

	void build(int m) {
		build(m, [](int i) -> X { return MX::I(); });
	}
	template <std::ranges::input_range R>
	void build(const R& v) {
		build(v.size(), [&](int i) -> X { return v[i]; });
	}
	template <typename F>
	void build(int m, F init) {
		N = m, LOG = 1;
		while ((1 << LOG) < N) ++LOG;
		size = 1 << LOG;
		dat.assign(size << 1, MX::I());
		laz.assign(size, MA::I());
		has_laz.assign(size, false);
		for (int i = 0; i < N; i++) dat[size + i] = init(i);
		for (int i = size - 1; i >= 1; i--) update(i);
	}

	void update(int k) { dat[k] = MX::O(dat[2 * k], dat[2 * k + 1]); }
	void set(int p, X x) {
		assert(0 <= p && p < N);
		p += size;
		for (int i = LOG; i >= 1; i--) push(p >> i);
		dat[p] = x;
		for (int i = 1; i <= LOG; i++) update(p >> i);
	}
	void multiply(int p, const X& x) {
		assert(0 <= p && p < N);
		p += size;
		for (int i = LOG; i >= 1; i--) push(p >> i);
		dat[p] = MX::O(dat[p], x);
		for (int i = 1; i <= LOG; i++) update(p >> i);
	}

	X get(int p) {
		assert(0 <= p && p < N);
		p += size;
		for (int i = LOG; i >= 1; i--) push(p >> i);
		return dat[p];
	}

	std::vector<X> get() {
		for (int k = 0; k < size; k++) push(k);
		return {dat.begin() + size, dat.begin() + size + N};
	}

	X prod(int l, int r) {
		assert(0 <= l && l <= r && r <= N);
		if (l == r) return MX::I();
		l += size, r += size;
		for (int i = LOG; i >= 1; i--) {
			if (((l >> i) << i) != l) push(l >> i);
			if (((r >> i) << i) != r) push((r - 1) >> i);
		}
		X xl = MX::I(), xr = MX::I();
		while (l < r) {
			if (l & 1) xl = MX::O(xl, dat[l++]);
			if (r & 1) xr = MX::O(dat[--r], xr);
			l >>= 1, r >>= 1;
		}
		return MX::O(xl, xr);
	}

	X prod() { return dat[1]; }
	template <typename... Args>
	X operator()(Args... args) { return prod(args...); }
	template <typename... Args>
	X operator[](Args... args) { return get(args...); }

	void apply(int l, int r, A a) {
		assert(0 <= l && l <= r && r <= N);
		if (l == r) return;
		l += size, r += size;
		for (int i = LOG; i >= 1; i--) {
			if (((l >> i) << i) != l) push(l >> i);
			if (((r >> i) << i) != r) push((r - 1) >> i);
		}
		int l2 = l, r2 = r;
		while (l < r) {
			if (l & 1) apply_at(l++, a);
			if (r & 1) apply_at(--r, a);
			l >>= 1, r >>= 1;
		}
		l = l2, r = r2;
		for (int i = 1; i <= LOG; i++) {
			if (((l >> i) << i) != l) update(l >> i);
			if (((r >> i) << i) != r) update((r - 1) >> i);
		}
	}

	template <typename F>
	int max_right(int l, const F check) {
		assert(0 <= l && l <= N);
		assert(check(MX::I()));
		if (l == N) return N;
		l += size;
		for (int i = LOG; i >= 1; i--) push(l >> i);
		X sm = MX::I();
		do {
			while (l % 2 == 0) l >>= 1;
			if (!check(MX::O(sm, dat[l]))) {
				while (l < size) {
					push(l);
					l = (2 * l);
					if (check(MX::O(sm, dat[l]))) {
						sm = MX::O(sm, dat[l++]);
					}
				}
				return l - size;
			}
			sm = MX::O(sm, dat[l++]);
		} while ((l & -l) != l);
		return N;
	}

	template <typename F>
	int min_left(int r, const F check) {
		assert(0 <= r && r <= N);
		assert(check(MX::I()));
		if (r == 0) return 0;
		r += size;
		for (int i = LOG; i >= 1; i--) push((r - 1) >> i);
		X sm = MX::I();
		do {
			r--;
			while (r > 1 && (r % 2)) r >>= 1;
			if (!check(MX::O(dat[r], sm))) {
				while (r < size) {
					push(r);
					r = (2 * r + 1);
					if (check(MX::O(dat[r], sm))) {
						sm = MX::O(dat[r--], sm);
					}
				}
				return r + 1 - size;
			}
			sm = MX::O(dat[r], sm);
		} while ((r & -r) != r);
		return 0;
	}

	// l <= i xor (xor_val) < r となる i 全体に apply
	void apply_xor_range(int l, int r, int xor_val, A a) {
		assert(!(N & (N - 1)));
		assert(0 <= xor_val && xor_val < N);
		assert(0 <= l && l <= r && r <= N);

		auto dfs = [&](auto& dfs, int idx, int seg_l, int seg_r) -> void {
			if (l <= seg_l && seg_r <= r) {
				return apply_at(idx, a);
			}
			if (r <= seg_l || seg_r <= l) return;
			push(idx);
			int seg_m = (seg_l + seg_r) / 2;
			int bit = (seg_r - seg_l) / 2;
			int left = 2 * idx + 0, right = 2 * idx + 1;
			if (xor_val & bit) std::swap(left, right);
			dfs(dfs, left, seg_l, seg_m);
			dfs(dfs, right, seg_m, seg_r);
			update(idx);
		};
		dfs(dfs, 1, 0, N);
	}

	private:
	inline int msb(const int &a) { return a ? 31 - __builtin_clz(a) : -1; }
	void apply_at(int k, A a) {
		long long sz = 1 << (LOG - msb(k));
		dat[k] = ActedMonoid::O(dat[k], a, sz);
		if (k < size) has_laz[k] = 1, laz[k] = MA::O(laz[k], a);
	}
	void push(int k) {
		if (!has_laz[k]) return;
		has_laz[k] = 0;
		apply_at(2 * k, laz[k]), apply_at(2 * k + 1, laz[k]);
		laz[k] = MA::I();
	}
};
// ===== END INCLUDE: lazy-segment-tree.hpp =====

template <typename T>
using sum_segtree = SegmentTree<MONOID::Add<T>>;
template <typename T>
using min_segtree = SegmentTree<MONOID::Min<T>>;
template <typename T>
using max_segtree = SegmentTree<MONOID::Max<T>>;

template <typename T, T MNF = std::numeric_limits<T>::min()>
using addmax_lazyseg = LazySegmentTree<ACTED_MONOID::Add_Max<T, MNF>>;
template <typename T, T INF = std::numeric_limits<T>::max()>
using addmin_lazyseg = LazySegmentTree<ACTED_MONOID::Add_Min<T, INF>>;
template <typename T>
using addsum_lazyseg = LazySegmentTree<ACTED_MONOID::Add_Sum<T>>;
template <typename T, T MNF = std::numeric_limits<T>::min()>
using updatemax_lazyseg = LazySegmentTree<ACTED_MONOID::Update_Max<T, MNF>>;
template <typename T, T INF = std::numeric_limits<T>::max()>
using updatemin_lazyseg = LazySegmentTree<ACTED_MONOID::Update_Min<T, INF>>;
template <typename T>
using updatesum_lazyseg = LazySegmentTree<ACTED_MONOID::Update_Sum<T>>;
// ===== END INCLUDE: ../../segment-tree/lazy-segment-tree-utility.hpp =====
// ===== BEGIN INCLUDE: ../../data-structure/union-find.hpp =====

#include <vector>
#include <ranges>

struct UnionFind {
	std::vector<int> data, nxt;
	UnionFind(int N) : data(N, -1), nxt(std::views::iota(0, N) | std::ranges::to<std::vector>()) {}

	int find(int k) { return data[k] < 0 ? k : data[k] = find(data[k]); }

	int unite(int x, int y) {
		if ((x = find(x)) == (y = find(y))) return false;
		if (data[x] > data[y]) std::swap(x, y);
		data[x] += data[y];
		data[y] = x;
		std::swap(nxt[x], nxt[y]);
		return true;
	}

	// f(x, y) : x に y をマージ
	template <typename F>
	int unite(int x, int y, const F &f) {
		if ((x = find(x)) == (y = find(y))) return false;
		if (data[x] > data[y]) std::swap(x, y);
		data[x] += data[y];
		data[y] = x;
		f(x, y);
		std::swap(nxt[x], nxt[y]);
		return true;
	}

	// g(x, y) : y に x をマージ
	template <typename F, typename G>
	int unite(int x, int y, const F &f, const G &g) {
		if ((x = find(x)) == (y = find(y))) return false;
		if (data[x] > data[y]) {
			g(x, y);
			std::swap(x, y);
		}
		else f(x, y);
		data[x] += data[y];
		data[y] = x;
		return true;
	}

	int size(int k) { return -data[find(k)]; }

	int same(int x, int y) { return find(x) == find(y); }

	std::vector<int> enumerate(int i) {
		std::vector<int> res{i};
		for (int j = nxt[i]; j != i; j = nxt[j]) res.push_back(j);
		return res;
	}

	std::vector<std::vector<int>> groups() {
		std::vector<std::vector<int>> ret;
		std::vector<bool> vis(data.size());
		for (int u = 0; u < (int)data.size(); ++u) if (!vis[u]) {
			ret.emplace_back(enumerate(u));
			for (auto& v : ret.back()) vis[v] = 1;
		}
		return ret;
	}
};
// ===== END INCLUDE: ../../data-structure/union-find.hpp =====

void yamada::solve()
{
	IN(N,M,P,Q,D);
	UnionFind uf(N),UF(N);
	rep(M){
		IN(u,v,w); --u; --v;
		if(w>=P){
			UF.unite(u,v);
		}
		if(w>=P+Q){
			uf.unite(u,v);
		}
	}
	sum_segtree<ll> seg(vl(N,0));
	vc<bool> vs(N);
	out=UF.groups()|SUM(GR)->ll{
		each(U,GR)seg.set(U,1);
		auto ans=GR|SUM(u0)->ll{
			if(vs[u0])return 0;
			auto gr=uf.enumerate(u0);
			each(u,gr)vs[u]=1;
			each(u,gr)seg.set(u,0);
			auto ans=gr|SUM(u){
				ll ans=len(gr)-1;
				ans+=seg(0,u);
				if(u+D+1<N)ans+=seg(u+D+1,N);
				return ans;
			};
			each(u,gr)seg.set(u,1);
			return ans;
		};
		each(U,GR)seg.set(U,0);
		return ans;
	};
}
