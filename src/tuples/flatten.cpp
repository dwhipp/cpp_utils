module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:flatten;

export namespace tuples {

template <typename... Ts> constexpr auto flatten(std::tuple<Ts...> outer) {
  return std::apply([](auto... inner) { return std::tuple_cat(inner...); },
                    outer);
}

} // namespace tuples
