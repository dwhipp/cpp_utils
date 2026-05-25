module;

#include <tuple>
#include <optional>

export module dwhipp.cpp_utils.tuples:index_of;

export namespace tuples {

template <typename Pred, typename Tuple>
constexpr std::optional<std::size_t> index_of(Pred pred, Tuple in) {
  return [&]<std::size_t... Is>(std::index_sequence<Is...>) {
    std::optional<std::size_t> index;
    (void)((pred(std::get<Is>(in)) ? (index = Is, true) : false) || ...);
    return index;
  }(std::make_index_sequence<std::tuple_size_v<Tuple>>{});
}

}