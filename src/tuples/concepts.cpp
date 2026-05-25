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

template <auto LessThanP, typename... Ts>
struct IsTruePairwiseAlongSequence;

template <auto LessThanP>
struct IsTruePairwiseAlongSequence<LessThanP> {
  static constexpr bool value = true;
};

template <auto LessThanP, typename T1>
struct IsTruePairwiseAlongSequence<LessThanP, T1> {
  static constexpr bool value = true;
};

template <auto LessThanP, typename T1, typename T2, typename... Ts>
struct IsTruePairwiseAlongSequence<LessThanP, T1, T2, Ts...> {
  static constexpr bool value = IsTruePairwiseAlongSequence<LessThanP, T2, Ts...>::value &&
                         LessThanP.template operator()<T1, T2>();
};

template <auto LessThanP, typename... Ts>
concept PairwiseAlongSequence = (IsTruePairwiseAlongSequence<LessThanP, Ts...>::value);



}  // namespace tuples