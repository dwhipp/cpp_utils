module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:concepts;

export namespace tuples {

template <typename T>
concept PairLike = requires {
  { std::get<0>(std::declval<T>()) };
  { std::get<1>(std::declval<T>()) };
};


template <typename T>
concept TupleLike = requires {
  { std::tuple_size_v<T> };
};

}  // namespace tuples