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
