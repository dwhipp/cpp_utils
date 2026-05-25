module;

#include <array>
#include <numeric>
#include <tuple>

export module dwhipp.cpp_utils.tuples:sort;

import :visit_index;

namespace tuples {
// constructs a mapping of indices that would sort the given tuple using
// a compile-time predicate.
template <auto LessThan, typename TupleRef,
          typename Tuple = std::remove_cvref_t<TupleRef>,
          std::size_t N = std::tuple_size_v<Tuple>>
constexpr auto sorted_tuple_indices(TupleRef &&tuple) {
  std::array<std::size_t, N> indices;
  std::iota(indices.begin(), indices.end(), 0);
  if constexpr (N > 1) {
    auto should_swap = [&](std::size_t i, std::size_t j) {
      return visit_index<N>(i, [&](auto I) {
        return visit_index<N>(j, [&](auto J) {
          using T1 = std::tuple_element_t<decltype(I)::value, Tuple>;
          using T2 = std::tuple_element_t<decltype(J)::value, Tuple>;
          return LessThan.template operator()<T2, T1>();
        });
      });
    };

    for (std::size_t i = 0; i + 1 < N; ++i) {
      for (std::size_t j = 0; j + i + 1 < N; ++j) {
        if (should_swap(indices[j], indices[j + 1])) {
          std::swap(indices[j], indices[j + 1]);
        }
      }
    }
  }
  return indices;
}

export {

  template <auto LessThan, typename Tuple>
  constexpr auto sorted(Tuple &&tuple) {
    constexpr auto sorted_indices = sorted_tuple_indices<LessThan>(tuple);
    return [&]<std::size_t... I>(std::index_sequence<I...>) {
      return std::make_tuple(
          std::get<sorted_indices[I]>(std::forward<Tuple>(tuple))...);
    }(std::make_index_sequence<sorted_indices.size()>{});
  }

  // Returns the parity of the number of swaps needed to sort the tuple.
  // If odd, the parity is 1, if even, the parity is 0.
  template <auto LessThan, typename Tuple>
  constexpr int swaps_parity(Tuple &&tuple) {
    constexpr auto sorted_indices = sorted_tuple_indices<LessThan>(tuple);
    int inversions = 0;
    for (std::size_t i = 0; i < sorted_indices.size(); ++i) {
      for (std::size_t j = i + 1; j < sorted_indices.size(); ++j) {
        if (sorted_indices[i] > sorted_indices[j]) {
          inversions++;
        }
      }
    }
    return inversions % 2;
  }
}
} // namespace tuples