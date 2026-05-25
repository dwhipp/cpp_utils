module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:map;

export namespace tuples {

template <typename FunctionMap, typename Tuple>
constexpr auto map(FunctionMap &&fmap, Tuple tuple) {
  return std::apply(
      [&fmap](auto... args) { return std::make_tuple(fmap(args)...); }, tuple);
}

} // namespace tuples