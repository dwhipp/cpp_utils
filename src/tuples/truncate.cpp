module;

#include <tuple>
#include <utility>

export module dwhipp.cpp_utils.tuples:truncate;

export namespace tuples {
  
template <unsigned N, typename... Ts>
  requires(N <= sizeof...(Ts))
constexpr auto truncate(std::tuple<Ts...> in) {
  if constexpr (N == 0) {
    return std::tuple<>();
  } else {
    return [&in]<std::size_t... Is>(std::index_sequence<Is...>) {
      return std::tuple{std::get<Is>(in)...};
    }(std::make_index_sequence<N>{});
  }
}

template <unsigned N, typename... Ts>
  requires(N <= sizeof...(Ts))
constexpr auto drop_front(std::tuple<Ts...> in) {
  if constexpr (N == 0) {
    return in;
  } else {
    return [&in]<std::size_t... Is>(std::index_sequence<Is...>) {
      return std::tuple{std::get<Is + N>(in)...};
    }(std::make_index_sequence<sizeof...(Ts) - N>{});
  }
}

}  // namespace tuples
