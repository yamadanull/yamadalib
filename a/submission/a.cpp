/**
 * date    : 2026-12-12 22:33:17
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
using lld = long double;
template <typename T> using vc = vector<T>;
template <typename T> using vvc = vector<vector<T>>;
template <typename T> using vvvc = vector<vector<vector<T>>>;
template <typename T> using vvvvc = vector<vector<vector<vector<T>>>>;
using vint = vector<int>;
using vl = vector<long long>;
using vd = vector<double>;
using vs = vector<string>;
using vvl = vector<vector<long long>>;
using vvvl = vector<vector<vector<long long>>>;
using vvvvl = vector<vector<vector<vector<long long>>>>;
template <typename T> using minpq = priority_queue<T, vector<T>, greater<T>>;
template <typename T> using maxpq = priority_queue<T, vector<T>, less<T>>;
using pint = pair<int, int>;
using pl = pair<ll, ll>;
using vp = vector<pl>;
using vvp = vector<vector<pl>>;
using str = string;

template <typename T>
int len(const T &t) { return t.size(); }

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
	for (; n; x *= x, n >>= 1) ret *= (n & 1 ? x : 1);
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
vector<int> mkiota(int N) { return views::iota(0, N) | ranges::to<vector>(); }
template <typename T>
T mkrev(const T &v) { return v | views::reverse | ranges::to<vector>(); }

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
	CumulativeSum(vector<T> &A) : S(A.size() + 1) {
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
		mint inv = ((mint)deno).inverse();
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

template <bool FLUSH = false>
struct _out {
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
struct _YESNO {
	bool operator= (const bool& b) const { cout << (b ? "YES\n" : "NO\n"); return b; }
	bool operator()(const bool& b) const { cout << (b ? "YES\n" : "NO\n"); return b; }
};
struct _YesNo {
	bool operator= (const bool& b) const { cout << (b ? "Yes\n" : "No\n"); return b; }
	bool operator()(const bool& b) const { cout << (b ? "Yes\n" : "No\n"); return b; }
};
struct _yesno {
	bool operator= (const bool& b) const { cout << (b ? "yes\n" : "no\n"); return b; }
	bool operator()(const bool& b) const { cout << (b ? "yes\n" : "no\n"); return b; }
};
inline constexpr _out<false> out{};
inline constexpr _out<true> fout{};
inline constexpr _YESNO YESNO{};
inline constexpr _YesNo YesNo{};
inline constexpr _yesno yesno{};

struct IoSetupYamada {
	IoSetupYamada() {
		cin.tie(nullptr);
		ios::sync_with_stdio(false);
		cout << fixed << setprecision(15);
		cerr << fixed << setprecision(7);
	}
} iosetupyamada;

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

namespace yamadaAdaptorImpl {

template <class F = identity>
struct _All : ranges::range_adaptor_closure<_All<F>> {
	F f;
	constexpr _All() requires default_initializable<F> = default;
	constexpr explicit _All(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::all_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _All<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Any : ranges::range_adaptor_closure<_Any<F>> {
	F f;
	constexpr _Any() requires default_initializable<F> = default;
	constexpr explicit _Any(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::any_of(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _Any<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _BinarySearch : ranges::range_adaptor_closure<_BinarySearch<T>> {
	T x;
	explicit _BinarySearch(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::binary_search(forward<R>(r), x); }
};

template <class T>
struct _Contains : ranges::range_adaptor_closure<_Contains<T>> {
	T x;
	explicit _Contains(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::contains(forward<R>(r), x); }
};

template <class T>
struct _Count : ranges::range_adaptor_closure<T> {
	T x;
	explicit _Count(T x) : x(x) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::count(forward<R>(r), x); }
};

template <class F = identity>
struct _CountIf : ranges::range_adaptor_closure<_CountIf<F>> {
	F f;
	constexpr _CountIf() requires default_initializable<F> = default;
	constexpr explicit _CountIf(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::count_if(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _CountIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Each : ranges::range_adaptor_closure<_Each<F>> {
	F f;
	constexpr _Each() requires default_initializable<F> = default;
	constexpr explicit _Each(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::for_each(forward<R>(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
	template <class G>
	auto operator<<(G&& g) const { return _Each<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _Index : ranges::range_adaptor_closure<_Index<T>> {
	T x;
	explicit _Index(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		auto beg = ranges::begin(r);
		return ranges::distance(beg, ranges::find(beg, ranges::end(r), x));
	}
};

template <class F = identity>
struct _IndexIf : ranges::range_adaptor_closure<_IndexIf<F>> {
	F f;
	constexpr _IndexIf() requires default_initializable<F> = default;
	constexpr explicit _IndexIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		auto beg = ranges::begin(r);
		auto itr = ranges::find_if(beg, ranges::end(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::distance(beg, itr);
	}
	template <class G>
	auto operator<<(G&& g) const { return _IndexIf<decay_t<G>>(forward<G>(g)); }
};

struct _IsSorted : ranges::range_adaptor_closure<_IsSorted> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted(forward<R>(r)); }
};

struct _IsSortedUntil : ranges::range_adaptor_closure<_IsSortedUntil> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::is_sorted_until(forward<R>(r)); }
};

struct _Len : ranges::range_adaptor_closure<_Len> {
	template <ranges::input_range R>
	auto operator()(R&& r) const { return ranges::size(forward<R>(r)); }
};

template <class F = identity>
struct _Max : ranges::range_adaptor_closure<_Max<F>> {
	F f;
	constexpr _Max() requires default_initializable<F> = default;
	constexpr explicit _Max(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::max(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return _Max<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _MaxIndex : ranges::range_adaptor_closure<_MaxIndex<F>> {
	F f;
	constexpr _MaxIndex() requires default_initializable<F> = default;
	constexpr explicit _MaxIndex(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto v = views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::max_element(v) - v.begin();
	}
	template <class G>
	auto operator<<(G&& g) const { return _MaxIndex<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Min : ranges::range_adaptor_closure<_Min<F>> {
	F f;
	constexpr _Min() requires default_initializable<F> = default;
	constexpr explicit _Min(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		return ranges::min(views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}));
	}
	template <class G>
	auto operator<<(G&& g) const { return _Min<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _MinIndex : ranges::range_adaptor_closure<_MinIndex<F>> {
	F f;
	constexpr _MinIndex() requires default_initializable<F> = default;
	constexpr explicit _MinIndex(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto v = views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::min_element(v) - v.begin();
	}
	template <class G>
	auto operator<<(G&& g) const { return _MinIndex<decay_t<G>>(forward<G>(g)); }
};

template <class T>
struct _rIndex : ranges::range_adaptor_closure<_rIndex<T>> {
	T x;
	explicit _rIndex(T x) : x(x) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		auto beg = ranges::begin(r);
		return ranges::distance(beg, ranges::find_last(beg, ranges::end(r), x).begin());
	}
};

template <class F = identity>
struct _rIndexIf : ranges::range_adaptor_closure<_rIndexIf<F>> {
	F f;
	constexpr _rIndexIf() requires default_initializable<F> = default;
	constexpr explicit _rIndexIf(F f) : f(move(f)) {}
	template <ranges::forward_range R>
	auto operator()(R&& r) const {
		auto beg = ranges::begin(r);
		auto itr = ranges::find_last_if(beg, ranges::end(r), [f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		}).begin();
		return ranges::distance(beg, itr);
	}
	template <class G>
	auto operator<<(G&& g) const { return _rIndexIf<decay_t<G>>(forward<G>(g)); }
};

template <class F = identity>
struct _Sum : ranges::range_adaptor_closure<_Sum<F>> {
	F f;
	constexpr _Sum() requires default_initializable<F> = default;
	constexpr explicit _Sum(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto v = views::transform(forward<R>(r), [f = f](auto&& t) mutable {
			if constexpr (invocable<F&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
		return ranges::fold_left(v, ranges::range_value_t<decltype(v)>{}, plus<>{});
	}
	template <class G>
	auto operator<<(G&& g) const { return _Sum<decay_t<G>>(forward<G>(g)); }
};

} // namespace yamadaAdaptorImpl

template <class T> auto BinarySearch(T x) { return yamadaAdaptorImpl::_BinarySearch(x); }
template <class T> auto Contains(T x) { return yamadaAdaptorImpl::_Contains(x); }
template <class T> auto Count(T x) { return yamadaAdaptorImpl::_Count(x); }
template <class T> auto Index(T x) { return yamadaAdaptorImpl::_Index(x); }
template <class T> auto rIndex(T x) { return yamadaAdaptorImpl::_rIndex(x); }
inline constexpr yamadaAdaptorImpl::_All All{};
inline constexpr yamadaAdaptorImpl::_Any Any{};
inline constexpr yamadaAdaptorImpl::_CountIf CountIf{};
inline constexpr yamadaAdaptorImpl::_Each Each{};
inline constexpr yamadaAdaptorImpl::_IndexIf IndexIf{};
inline constexpr yamadaAdaptorImpl::_IsSorted IsSorted{};
inline constexpr yamadaAdaptorImpl::_IsSortedUntil IsSortedUntil{};
inline constexpr yamadaAdaptorImpl::_Len Len{};
inline constexpr yamadaAdaptorImpl::_Max Max{};
inline constexpr yamadaAdaptorImpl::_MaxIndex MaxIndex{};
inline constexpr yamadaAdaptorImpl::_Min Min{};
inline constexpr yamadaAdaptorImpl::_MinIndex MinIndex{};
inline constexpr yamadaAdaptorImpl::_rIndexIf rIndexIf{};
inline constexpr yamadaAdaptorImpl::_Sum Sum{};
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

namespace yamadaAdaptorImpl {

struct _DropWhile{
	template<class F>
	auto operator<<(F&& f) const {
		return views::drop_while([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};
struct _Filter{
	template<class F>
	auto operator<<(F&& f) const {
		return views::filter([f = f](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};
struct _Map {
	template<class F>
	auto operator<<(F&& f) const {
		return views::transform([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};
template <class F = ranges::less>
struct _Sorted : ranges::range_adaptor_closure<_Sorted<F>> {
	F f;
	constexpr _Sorted() requires default_initializable<F> = default;
	constexpr explicit _Sorted(F f) : f(move(f)) {}
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto ans = views::all(r) | ranges::to<vector>();
		ranges::sort(ans, f);
		return ans;
	}
	template <class G>
	auto operator<<(G&& g) const { return _Sorted<decay_t<G>>(forward<G>(g)); }
};
struct _TakeWhile{
	template<class F>
	auto operator<<(F&& f) const {
		return views::take_while([f = forward<F>(f)](auto&& t) mutable -> decltype(auto) {
			if constexpr (invocable<decltype(f)&, decltype(t)>) return invoke(f, forward<decltype(t)>(t));
			else return apply(f, forward<decltype(t)>(t));
		});
	}
};
struct _Uniqued : ranges::range_adaptor_closure<_Uniqued> {
	template <ranges::input_range R>
	auto operator()(R&& r) const {
		auto ans = views::all(r) | ranges::to<vector>();
		ranges::sort(ans);
		ans.erase(ranges::unique(ans).begin(), ans.end());
		return ans;
	}
};

} // namespace adaptorImpl

inline constexpr yamadaAdaptorImpl::_DropWhile DropWhile{};
inline constexpr yamadaAdaptorImpl::_Filter Filter{};
inline constexpr yamadaAdaptorImpl::_Map Map{};
inline constexpr yamadaAdaptorImpl::_Sorted Sorted{};
inline constexpr yamadaAdaptorImpl::_TakeWhile TakeWhile{};
inline constexpr yamadaAdaptorImpl::_Uniqued Uniqued{};

template <int K>
constexpr auto Adjacent = views::adjacent<K>;
constexpr auto Chunk = views::chunk;
constexpr auto Drop = views::drop;
constexpr auto Enumerate = views::enumerate;
constexpr auto Iota = views::iota;
constexpr auto Join = views::join;
constexpr auto Product = views::cartesian_product;
constexpr auto Reversed = views::reverse;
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

#define ALL1(x) All << [&](auto x)
#define ALL2(x, y) All << [&](auto x, auto y)
#define ALL3(x, y, z) All << [&](auto x, auto y, auto z)
#define ALL4(x, y, z, u) All << [&](auto x, auto y, auto z, auto u)
#define ALL5(x, y, z, u, v) All << [&](auto x, auto y, auto z, auto u, auto v)
#define ALL6(x, y, z, u, v, w) All << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define ALL(...) OVERLOAD6(__VA_ARGS__, ALL6, ALL5, ALL4, ALL3, ALL2, ALL1)(__VA_ARGS__)

#define ANY1(x) Any << [&](auto x)
#define ANY2(x, y) Any << [&](auto x, auto y)
#define ANY3(x, y, z) Any << [&](auto x, auto y, auto z)
#define ANY4(x, y, z, u) Any << [&](auto x, auto y, auto z, auto u)
#define ANY5(x, y, z, u, v) Any << [&](auto x, auto y, auto z, auto u, auto v)
#define ANY6(x, y, z, u, v, w) Any << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define ANY(...) OVERLOAD6(__VA_ARGS__, ANY6, ANY5, ANY4, ANY3, ANY2, ANY1)(__VA_ARGS__)

#define COUNT1(x) CountIf << [&](auto x)
#define COUNT2(x, y) CountIf << [&](auto x, auto y)
#define COUNT3(x, y, z) CountIf << [&](auto x, auto y, auto z)
#define COUNT4(x, y, z, u) CountIf << [&](auto x, auto y, auto z, auto u)
#define COUNT5(x, y, z, u, v) CountIf << [&](auto x, auto y, auto z, auto u, auto v)
#define COUNT6(x, y, z, u, v, w) CountIf << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define COUNT(...) OVERLOAD6(__VA_ARGS__, COUNT6, COUNT5, COUNT4, COUNT3, COUNT2, COUNT1)(__VA_ARGS__)

#define DROP1(x) DropWhile << [&](auto x)
#define DROP2(x, y) DropWhile << [&](auto x, auto y)
#define DROP3(x, y, z) DropWhile << [&](auto x, auto y, auto z)
#define DROP4(x, y, z, u) DropWhile << [&](auto x, auto y, auto z, auto u)
#define DROP5(x, y, z, u, v) DropWhile << [&](auto x, auto y, auto z, auto u, auto v)
#define DROP6(x, y, z, u, v, w) DropWhile << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define DROP(...) OVERLOAD6(__VA_ARGS__, DROP6, DROP5, DROP4, DROP3, DROP2, DROP1)(__VA_ARGS__)

#define EACH1(x) Each << [&](auto x)
#define EACH2(x, y) Each << [&](auto x, auto y)
#define EACH3(x, y, z) Each << [&](auto x, auto y, auto z)
#define EACH4(x, y, z, u) Each << [&](auto x, auto y, auto z, auto u)
#define EACH5(x, y, z, u, v) Each << [&](auto x, auto y, auto z, auto u, auto v)
#define EACH6(x, y, z, u, v, w) Each << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define EACH(...) OVERLOAD6(__VA_ARGS__, EACH6, EACH5, EACH4, EACH3, EACH2, EACH1)(__VA_ARGS__)

#define FILTER1(x) Filter << [&](auto x)
#define FILTER2(x, y) Filter << [&](auto x, auto y)
#define FILTER3(x, y, z) Filter << [&](auto x, auto y, auto z)
#define FILTER4(x, y, z, u) Filter << [&](auto x, auto y, auto z, auto u)
#define FILTER5(x, y, z, u, v) Filter << [&](auto x, auto y, auto z, auto u, auto v)
#define FILTER6(x, y, z, u, v, w) Filter << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define FILTER(...) OVERLOAD6(__VA_ARGS__, FILTER6, FILTER5, FILTER4, FILTER3, FILTER2, FILTER1)(__VA_ARGS__)

#define INDEX1(x) IndexIf << [&](auto x)
#define INDEX2(x, y) IndexIf << [&](auto x, auto y)
#define INDEX3(x, y, z) IndexIf << [&](auto x, auto y, auto z)
#define INDEX4(x, y, z, u) IndexIf << [&](auto x, auto y, auto z, auto u)
#define INDEX5(x, y, z, u, v) IndexIf << [&](auto x, auto y, auto z, auto u, auto v)
#define INDEX6(x, y, z, u, v, w) IndexIf << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define INDEX(...) OVERLOAD6(__VA_ARGS__, INDEX6, INDEX5, INDEX4, INDEX3, INDEX2, INDEX1)(__VA_ARGS__)

#define MAP1(x) Map << [&](auto x)
#define MAP2(x, y) Map << [&](auto x, auto y)
#define MAP3(x, y, z) Map << [&](auto x, auto y, auto z)
#define MAP4(x, y, z, u) Map << [&](auto x, auto y, auto z, auto u)
#define MAP5(x, y, z, u, v) Map << [&](auto x, auto y, auto z, auto u, auto v)
#define MAP6(x, y, z, u, v, w) Map << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAP(...) OVERLOAD6(__VA_ARGS__, MAP6, MAP5, MAP4, MAP3, MAP2, MAP1)(__VA_ARGS__)

#define MAX1(x) Max << [&](auto x)
#define MAX2(x, y) Max << [&](auto x, auto y)
#define MAX3(x, y, z) Max << [&](auto x, auto y, auto z)
#define MAX4(x, y, z, u) Max << [&](auto x, auto y, auto z, auto u)
#define MAX5(x, y, z, u, v) Max << [&](auto x, auto y, auto z, auto u, auto v)
#define MAX6(x, y, z, u, v, w) Max << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAX(...) OVERLOAD6(__VA_ARGS__, MAX6, MAX5, MAX4, MAX3, MAX2, MAX1)(__VA_ARGS__)

#define MAXID1(x) MaxIndex << [&](auto x)
#define MAXID2(x, y) MaxIndex << [&](auto x, auto y)
#define MAXID3(x, y, z) MaxIndex << [&](auto x, auto y, auto z)
#define MAXID4(x, y, z, u) MaxIndex << [&](auto x, auto y, auto z, auto u)
#define MAXID5(x, y, z, u, v) MaxIndex << [&](auto x, auto y, auto z, auto u, auto v)
#define MAXID6(x, y, z, u, v, w) MaxIndex << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MAXID(...) OVERLOAD6(__VA_ARGS__, MAXID6, MAXID5, MAXID4, MAXID3, MAXID2, MAXID1)(__VA_ARGS__)

#define MIN1(x) Min << [&](auto x)
#define MIN2(x, y) Min << [&](auto x, auto y)
#define MIN3(x, y, z) Min << [&](auto x, auto y, auto z)
#define MIN4(x, y, z, u) Min << [&](auto x, auto y, auto z, auto u)
#define MIN5(x, y, z, u, v) Min << [&](auto x, auto y, auto z, auto u, auto v)
#define MIN6(x, y, z, u, v, w) Min << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MIN(...) OVERLOAD6(__VA_ARGS__, MIN6, MIN5, MIN4, MIN3, MIN2, MIN1)(__VA_ARGS__)

#define MINID1(x) MinIndex << [&](auto x)
#define MINID2(x, y) MinIndex << [&](auto x, auto y)
#define MINID3(x, y, z) MinIndex << [&](auto x, auto y, auto z)
#define MINID4(x, y, z, u) MinIndex << [&](auto x, auto y, auto z, auto u)
#define MINID5(x, y, z, u, v) MinIndex << [&](auto x, auto y, auto z, auto u, auto v)
#define MINID6(x, y, z, u, v, w) MinIndex << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define MINID(...) OVERLOAD6(__VA_ARGS__, MINID6, MINID5, MINID4, MINID3, MINID2, MINID1)(__VA_ARGS__)

#define RINDEX1(x) rIndexIf << [&](auto x)
#define RINDEX2(x, y) rIndexIf << [&](auto x, auto y)
#define RINDEX3(x, y, z) rIndexIf << [&](auto x, auto y, auto z)
#define RINDEX4(x, y, z, u) rIndexIf << [&](auto x, auto y, auto z, auto u)
#define RINDEX5(x, y, z, u, v) rIndexIf << [&](auto x, auto y, auto z, auto u, auto v)
#define RINDEX6(x, y, z, u, v, w) rIndexIf << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define RINDEX(...) OVERLOAD6(__VA_ARGS__, RINDEX6, RINDEX5, RINDEX4, RINDEX3, RINDEX2, RINDEX1)(__VA_ARGS__)

#define SORTED(a, b) Sorted << [&](auto a, auto b)

#define SUM1(x) Sum << [&](auto x)
#define SUM2(x, y) Sum << [&](auto x, auto y)
#define SUM3(x, y, z) Sum << [&](auto x, auto y, auto z)
#define SUM4(x, y, z, u) Sum << [&](auto x, auto y, auto z, auto u)
#define SUM5(x, y, z, u, v) Sum << [&](auto x, auto y, auto z, auto u, auto v)
#define SUM6(x, y, z, u, v, w) Sum << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define SUM(...) OVERLOAD6(__VA_ARGS__, SUM6, SUM5, SUM4, SUM3, SUM2, SUM1)(__VA_ARGS__)

#define TAKE1(x) TakeWhile << [&](auto x)
#define TAKE2(x, y) TakeWhile << [&](auto x, auto y)
#define TAKE3(x, y, z) TakeWhile << [&](auto x, auto y, auto z)
#define TAKE4(x, y, z, u) TakeWhile << [&](auto x, auto y, auto z, auto u)
#define TAKE5(x, y, z, u, v) TakeWhile << [&](auto x, auto y, auto z, auto u, auto v)
#define TAKE6(x, y, z, u, v, w) TakeWhile << [&](auto x, auto y, auto z, auto u, auto v, auto w)
#define TAKE(...) OVERLOAD6(__VA_ARGS__, TAKE6, TAKE5, TAKE4, TAKE3, TAKE2, TAKE1)(__VA_ARGS__)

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

namespace yamada {
void solve();
}
int main() { yamada::solve(); }
// ===== END INCLUDE: ../../template/template.hpp =====
// ===== BEGIN INCLUDE: ../../graph/graph-template.hpp =====

#include <vector>
#include <iostream>

template <typename T>
struct edge {
	int src, to;
	T cost;

	edge(int _to, T _cost) : src(-1), to(_to), cost(_cost) {}
	edge(int _src, int _to, T _cost) : src(_src), to(_to), cost(_cost) {}

	edge &operator=(const int &x) {
		to = x;
		return *this;
	}

	operator int() const { return to; }
};
template <typename T>
using Edges = std::vector<edge<T>>;
template <typename T>
using WeightedGraph = std::vector<Edges<T>>;
using UnweightedGraph = std::vector<std::vector<int>>;

// Input of (Unweighted) Graph
UnweightedGraph graph(int N, int M = -1, bool is_directed = false, bool is_1origin = true) {
	UnweightedGraph g(N);
	if (M == -1) M = N - 1;
	for (int _ = 0; _ < M; _++) {
		int x, y;
		std::cin >> x >> y;
		if (is_1origin) x--, y--;
		g[x].push_back(y);
		if (!is_directed) g[y].push_back(x);
	}
	return g;
}

// Input of Weighted Graph
template <typename T>
WeightedGraph<T> wgraph(int N, int M = -1, bool is_directed = false, bool is_1origin = true) {
	WeightedGraph<T> g(N);
	if (M == -1) M = N - 1;
	for (int _ = 0; _ < M; _++) {
		int x, y; std::cin >> x >> y;
		T c; std::cin >> c;
		if (is_1origin) x--, y--;
		g[x].emplace_back(x, y, c);
		if (!is_directed) g[y].emplace_back(y, x, c);
	}
	return g;
}
// ===== END INCLUDE: ../../graph/graph-template.hpp =====
// ===== BEGIN INCLUDE: ../../modulo/binomial.hpp =====

#include <cassert>
#include <type_traits>
#include <vector>

// コンストラクタの MAX に 「C(n, r) や fac(n) でクエリを投げる最大の n 」
// を入れると倍速くらいになる
// mod を超えて前計算して 0 割りを踏むバグは対策済み
template <typename T>
struct Binomial {
	std::vector<T> f, g, h;
	Binomial(int MAX = 0) {
		assert(T::get_mod() != 0 && "Binomial<mint>()");
		f.resize(1, T{1});
		g.resize(1, T{1});
		h.resize(1, T{1});
		if (MAX > 0) extend(MAX + 1);
	}

	void extend(int m = -1) {
		int n = f.size();
		if (m == -1) m = n * 2;
		m = min<int>(m, T::get_mod());
		if (n >= m) return;
		f.resize(m);
		g.resize(m);
		h.resize(m);
		for (int i = n; i < m; i++) f[i] = f[i - 1] * T(i);
		g[m - 1] = f[m - 1].inverse();
		h[m - 1] = g[m - 1] * f[m - 2];
		for (int i = m - 2; i >= n; i--) {
			g[i] = g[i + 1] * T(i + 1);
			h[i] = g[i] * f[i - 1];
		}
	}

	T fac(int i) {
		if (i < 0) return T(0);
		while (i >= (int)f.size()) extend();
		return f[i];
	}

	T finv(int i) {
		if (i < 0) return T(0);
		while (i >= (int)g.size()) extend();
		return g[i];
	}

	T inv(int i) {
		if (i < 0) return -inv(-i);
		while (i >= (int)h.size()) extend();
		return h[i];
	}

	T C(int n, int r) {
		if (n < 0 || n < r || r < 0) return T(0);
		return fac(n) * finv(n - r) * finv(r);
	}

	inline T operator()(int n, int r) { return C(n, r); }

	template <typename I>
	T multinomial(const std::vector<I>& r) {
		static_assert(std::is_integral<I>::value == true);
		int n = 0;
		for (auto& x : r) {
			if (x < 0) return T(0);
			n += x;
		}
		T res = fac(n);
		for (auto& x : r) res *= finv(x);
		return res;
	}

	template <typename I>
	T operator()(const std::vector<I>& r) {
		return multinomial(r);
	}

	T C_naive(int n, int r) {
		if (n < 0 || n < r || r < 0) return T(0);
		T ret = T(1);
		r = std::min(r, n - r);
		for (int i = 1; i <= r; ++i) ret *= inv(i) * (n--);
		return ret;
	}

	T P(int n, int r) {
		if (n < 0 || n < r || r < 0) return T(0);
		return fac(n) * finv(n - r);
	}

	// [x^r] 1 / (1-x)^n
	T H(int n, int r) {
		if (n < 0 || r < 0) return T(0);
		return r == 0 ? 1 : C(n + r - 1, r);
	}
};
// ===== END INCLUDE: ../../modulo/binomial.hpp =====
// ===== BEGIN INCLUDE: ../../modint/montgomery-modint.hpp =====

#include <cstdint>
#include <iostream>
#include <ostream>

template <std::uint32_t mod>
struct LazyMontgomeryModInt {
	using mint = LazyMontgomeryModInt;
	using i32 = std::int32_t;
	using u32 = std::uint32_t;
	using u64 = std::uint64_t;

	static constexpr u32 get_r() {
		u32 ret = mod;
		for (i32 i = 0; i < 4; ++i) ret *= 2 - mod * ret;
		return ret;
	}

	static constexpr u32 r = get_r();
	static constexpr u32 n2 = -u64(mod) % mod;
	static_assert(mod < (1 << 30), "invalid, mod >= 2 ^ 30");
	static_assert((mod & 1) == 1, "invalid, mod % 2 == 0");
	static_assert(r * mod == 1, "this code has bugs.");

	u32 a;

	constexpr LazyMontgomeryModInt() : a(0) {}
	constexpr LazyMontgomeryModInt(const int64_t &b)
			: a(reduce(u64(b % mod + mod) * n2)){};

	static constexpr u32 reduce(const u64 &b) {
		return (b + u64(u32(b) * u32(-r)) * mod) >> 32;
	}

	constexpr mint &operator+=(const mint &b) {
		if (i32(a += b.a - 2 * mod) < 0) a += 2 * mod;
		return *this;
	}

	constexpr mint &operator-=(const mint &b) {
		if (i32(a -= b.a) < 0) a += 2 * mod;
		return *this;
	}

	constexpr mint &operator*=(const mint &b) {
		a = reduce(u64(a) * b.a);
		return *this;
	}

	constexpr mint &operator/=(const mint &b) {
		*this *= b.inverse();
		return *this;
	}

	constexpr mint operator+(const mint &b) const { return mint(*this) += b; }
	constexpr mint operator-(const mint &b) const { return mint(*this) -= b; }
	constexpr mint operator*(const mint &b) const { return mint(*this) *= b; }
	constexpr mint operator/(const mint &b) const { return mint(*this) /= b; }
	constexpr bool operator==(const mint &b) const {
		return (a >= mod ? a - mod : a) == (b.a >= mod ? b.a - mod : b.a);
	}
	constexpr bool operator!=(const mint &b) const {
		return (a >= mod ? a - mod : a) != (b.a >= mod ? b.a - mod : b.a);
	}
	constexpr mint operator-() const { return mint() - mint(*this); }
	constexpr mint operator+() const { return mint(*this); }

	constexpr mint pow(u64 n) const {
		mint ret(1), mul(*this);
		while (n > 0) {
			if (n & 1) ret *= mul;
			mul *= mul;
			n >>= 1;
		}
		return ret;
	}

	constexpr mint inverse() const {
		int x = get(), y = mod, u = 1, v = 0, t = 0, tmp = 0;
		while (y > 0) {
			t = x / y;
			x -= t * y, u -= t * v;
			tmp = x, x = y, y = tmp;
			tmp = u, u = v, v = tmp;
		}
		return mint{u};
	}

	friend std::ostream &operator<<(std::ostream &os, const mint &b) {
		return os << b.get();
	}

	friend std::istream &operator>>(std::istream &is, mint &b) {
		int64_t t;
		is >> t;
		b = LazyMontgomeryModInt<mod>(t);
		return (is);
	}

	constexpr u32 get() const {
		u32 ret = reduce(a);
		return ret >= mod ? ret - mod : ret;
	}

	static constexpr u32 get_mod() { return mod; }
};
// ===== END INCLUDE: ../../modint/montgomery-modint.hpp =====

using mint = LazyMontgomeryModInt<998244353>;
Binomial<mint> binom;
void yamada::solve()
{
	IN(N); N*=2;
	UnweightedGraph g=graph(N,N/2);
	vl fn(N);
	rep(u,N)each(v,g[u])if(u==v)fn[u]=1;
	mint ans=0;
	auto F=[&](ll cnt)->mint{ // 1-2^-cnt
		return -binom.inv(2).pow(cnt)+1;
	};
	auto G=[&](ll u)->mint{return fn[u]?1:F(len(g[u]));};
	ans+=Iota(0,N)|Sum<<G;

	auto A=Iota(0,N)|Map<<G|rtov;
	CumulativeSum cum(A);

	ans+=Iota(0,N)|SUM(i)->mint{
		Sort(g[i]);
		ll n=len(g[i]);
		mint bns=cum()-A[i];
		if(fn[i])return bns;
		for(ll l=0,r=0;l<n;l=r){
			while(r<n&&g[i][l]==g[i][r])++r;
			ll j=g[i][l];
			bns-=A[j];
		}
		bns*=A[i];
		mint ans=0;
		for(ll l=0,r=0;l<n;l=r){
			while(r<n&&g[i][l]==g[i][r])++r;
			ll cnt=r-l;
			ll j=g[i][l];
			if(fn[j]){ans+=A[i];continue;}
			ans+=F(cnt-1); // 真ん中によって両方選ばれる
			{// 真ん中でjだけ選ばれる
				mint cns=binom.inv(2).pow(cnt);
				cns*=F(len(g[i])-cnt);
				ans+=cns;
			}
			{// 真ん中でiだけ選ばれる
				mint cns=binom.inv(2).pow(cnt);
				cns*=F(len(g[j])-cnt);
				ans+=cns;
			}
		}
		return ans+bns;
	};

	/* ans+=Product(Iota(0,N),Iota(0,N))|SUM(i,j)->mint{ */
	/* 	if(i==j)return 0; */
	/* 	if(fn[i])return G(j); */
	/* 	if(fn[j])return G(i); */
	/* 	ll cnt=0; each(k,g[i])cnt+=k==j; */
	/* 	if(!cnt)return F(len(g[i]))*F(len(g[j])); */

	/* 	mint bns=F(cnt-1); // 真ん中によって両方選ばれる */
	/* 	{// 真ん中でjだけ選ばれる */
	/* 		mint cns=binom.inv(2).pow(cnt); */
	/* 		cns*=F(len(g[i])-cnt); */
	/* 		bns+=cns; */
	/* 	} */
	/* 	{// 真ん中でiだけ選ばれる */
	/* 		mint cns=binom.inv(2).pow(cnt); */
	/* 		cns*=F(len(g[j])-cnt); */
	/* 		bns+=cns; */
	/* 	} */
	/* 	return bns; */
	/* }; */
	err(tof(ans));
	out=ans;
}
