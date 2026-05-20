module;

#include <utility>

export module dwhipp.cpp_utils.tuples:visit_index;

export namespace tuples {


// Helper to convert a runtime index to a compile-time constant
template <std::size_t N, typename Visitor>
constexpr auto visit_index(std::size_t index, Visitor&& visitor) {
  using ReturnType = decltype(std::forward<Visitor>(visitor)(
      std::integral_constant<std::size_t, 0>{}));

  return [&]<std::size_t... Is>(std::index_sequence<Is...>) -> ReturnType {
    using VPtr = std::remove_reference_t<Visitor>*;
    using FuncType = ReturnType (*)(VPtr);
    constexpr FuncType table[] = {[](VPtr v) -> ReturnType {
      return std::forward<Visitor>(*v)(
          std::integral_constant<std::size_t, Is>{});
    }...};
    return table[index](&visitor);
  }(std::make_index_sequence<N>{});
}

} // namespace tuples