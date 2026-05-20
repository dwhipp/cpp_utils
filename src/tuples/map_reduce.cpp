module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:map_reduce;

export namespace tuples {

enum class Associative { Left, Right };

template <auto reduce, auto zero = 0,
          Associative associativity = Associative::Left>
struct Monoid {
  template <typename T> struct Box {
    T value;
  };

  static constexpr auto lift = [](auto elem) { return Box{elem}; };
  static constexpr auto unlift = [](auto box) { return box.value; };

  template <typename A, typename B>
  friend constexpr auto operator+(Box<A> a, Box<B> b) {
    return Box{reduce(a.value, b.value)};
  }

  static constexpr auto left_fold(auto... elems) {
    return (Box{zero} + ... + elems);
  };
  static constexpr auto right_fold(auto... elems) {
    return (elems + ... + Box{zero});
  };
  static constexpr auto fold = [](auto... elems) {
    if constexpr (associativity == Associative::Left) {
      return left_fold(elems...);
    } else {
      return right_fold(elems...);
    }
  };
};

template <typename FunctionMap, typename Tuple>
constexpr auto map(FunctionMap &&fmap, Tuple tuple) {
  return std::apply(
      [&fmap](auto... args) { return std::make_tuple(fmap(args)...); }, tuple);
}


template <typename Monoidal, typename... Ts>
constexpr auto reduce(std::tuple<Ts...> tuple) {
  return Monoidal::unlift(
      std::apply(Monoidal::fold, map(Monoidal::lift, tuple)));
}

} // namespace tuples