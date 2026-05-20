module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:partition;

import :concepts;
import :queue_ops;

namespace tuples {

template <auto TypePredicate, TupleLike TrueTuple, TupleLike FalseTuple>
struct Partition {
  TrueTuple true_tuple;
  FalseTuple false_tuple;

  template <TupleLike T1, TupleLike T2>
  static constexpr auto Make(T1 t1, T2 t2) {
    return Partition<TypePredicate, T1, T2>{t1, t2};
  }

  template <typename E> constexpr auto Append(E e) const {
    if constexpr (TypePredicate.template operator()<E>()) {
      return Make(push_back(true_tuple, e), false_tuple);
    } else {
      return Make(true_tuple, push_back(false_tuple, e));
    }
  }
};

template <auto TypePredicate, TupleLike TrueTuple, TupleLike FalseTuple,
          typename Element>
constexpr auto
operator+(Partition<TypePredicate, TrueTuple, FalseTuple> partition,
          Element elem) {
  return partition.Append(elem);
}

export {

  // returns a tuple of tuples: the first containing elements from input
  // that match the predciate; the second containing those that don't
  template <auto TypePredicate, typename Tuple>
  constexpr auto partition(Tuple tuple_in) {
    return std::apply(
        [](auto... values_in) {
          Partition<TypePredicate, std::tuple<>, std::tuple<>> initial;
          return (initial + ... + values_in);
        },
        tuple_in);
  }

  template <auto TypePredicate, typename Tuple>
  constexpr auto grep(Tuple tuple_in) {
    return partition<TypePredicate>(tuple_in).true_tuple;
  }

} // export
} // namespace tuples
