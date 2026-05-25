module;

#include <tuple>
#include <type_traits>

export module dwhipp.cpp_utils.tuples:contains;
import :index_of;

export namespace tuples {

template <typename Pred, typename Tuple>
constexpr bool contains_match(Pred pred, Tuple in) {
  return index_of(pred, in).has_value();
}

constexpr bool contains_value(auto value, auto tuple) {
  auto predicate = [value](auto elem) {
    if constexpr (requires { {elem == value}; }) {
      return elem == value;
    } else {
      return false;
    }
  };
  return contains_match(predicate, tuple);
}

template <typename Type, typename Tuple>
constexpr bool contains_type(Tuple in) {
  auto predicate = [](auto elem) { return std::is_same_v<Type, decltype(elem)>; };
  return contains_match(predicate, in);
}

template <typename Type, auto Predicate, typename... Ts>
constexpr bool contains_equivalent_type(std::tuple<Ts...> in) {
  auto predicate = [](auto elem) { return Predicate.template operator()<decltype(elem), Type>(); };
  return contains_match(predicate, std::tuple<Ts...>{});
}

}