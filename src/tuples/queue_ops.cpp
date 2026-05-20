module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:queue_ops;

import :truncate;

export namespace tuples {

  template<typename E, typename... Ts>
  constexpr auto push_front(std::tuple<Ts...> t, E elem) {
    return std::tuple_cat(std::make_tuple(elem), t);
  }
  
  template<typename E, typename... Ts>
  constexpr auto push_back(std::tuple<Ts...> t, E elem) {
    return std::tuple_cat(t, std::make_tuple(elem));
  }

  template<typename T, typename... Ts>
  constexpr auto pop_front(std::tuple<T, Ts...> t) {
    return drop_front<1>(t);
  }

  template<typename T, typename... Ts>
  constexpr auto pop_back(std::tuple<Ts...> t) {
    return truncate<sizeof...(Ts) - 1>(t);
  }

  template<typename T, typename... Ts>
  constexpr T front(const std::tuple<T, Ts...>& t) {
    return std::get<0>(t);
  }

  template<typename T, typename... Ts>
  constexpr T& front(std::tuple<T, Ts...>& t) {
    return std::get<0>(t);
  }

  template<typename T, typename... Ts>
  constexpr T back(const std::tuple<Ts..., T>& t) {
    return std::get<sizeof...(Ts)>(t);
  }

  template<typename T, typename... Ts>
  constexpr T& back(std::tuple<Ts..., T>& t) {
    return std::get<sizeof...(Ts)>(t);
  }

  template<typename... Ts>
  constexpr bool empty(std::tuple<Ts...>) {
    return sizeof...(Ts) == 0;
  }

}
