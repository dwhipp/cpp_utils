module;

#include <tuple>

export module dwhipp.cpp_utils.tuples:zip;

import :concepts;
import :map_reduce;
import :sort;
import :contains;
import :queue_ops;

namespace tuples {

template <auto Equivalent, typename Reference, auto Zero> struct ZipConfig {
  static constexpr auto equals_p = Equivalent;
  static constexpr auto zero = Zero;
  static constexpr auto reference = Reference{};
};

struct NoValue {};

template <typename Config, typename Previous, PairLike... Accumulated>
struct Reduce {
  const std::tuple<Accumulated...> accumulated;
  const Previous previous;

  template <PairLike... A> static constexpr auto Make(std::tuple<A...> pairs) {
    return Reduce<Config, NoValue, A...>{pairs};
  }

  template <typename Element> constexpr auto NewElement(Element elem) const {
    return Reduce<Config, Element, Accumulated...>{accumulated, elem};
  }

  constexpr auto ResolveUnpaired() const {
    if constexpr (tuples::contains_equivalent_type<Previous, Config::equals_p>(
            Config::reference)) {
      std::tuple new_pair{previous, Config::zero};
      return Make(push_back(accumulated, new_pair));
    } else {
      std::tuple new_pair{Config::zero, previous};
      return Make(push_back(accumulated, new_pair));
    }
  }

  template <typename T> constexpr auto Merge(T term) const {
    if constexpr (std::is_same_v<Previous, NoValue>) {
      return NewElement(term);
    } else if constexpr (Config::equals_p
                             .template operator()<T, Previous>()) {
      std::tuple<Previous, T> new_pair = {previous, term};
      return Make(push_back(accumulated, new_pair));
    } else {
      return ResolveUnpaired().NewElement(term);
    }
  }

  constexpr auto Final() const {
    if constexpr (std::is_same_v<Previous, NoValue>) {
      return accumulated;
    } else {
      return ResolveUnpaired().Final();
    }
  }
};

template <typename NewElem, typename Config, typename Previous,
          PairLike... Accumulated>
auto operator+(Reduce<Config, Previous, Accumulated...> reduce,
               NewElem elem) {
  return reduce.Merge(elem);
}

export {
  template <auto LessThan, auto Zero, typename... T1s, typename... T2s>
    requires PairwiseAlongSequence<LessThan, std::tuple<T1s...>> &&
             PairwiseAlongSequence<LessThan, std::tuple<T2s...>>
  constexpr auto zip(std::tuple<T1s...> t1, std::tuple<T2s...> t2) {
    constexpr auto Equivalent = []<typename T1, typename T2>() {
      return !LessThan.template operator()<T1, T2>() &&
             !LessThan.template operator()<T2, T1>();
    };

    using Config = ZipConfig<Equivalent, std::tuple<T1s...>, Zero>;

    return std::apply(
        []<typename... Ts>(Ts... combined) {
          return (Reduce<Config, NoValue>{} + ... + combined).Final();
        },
        tuples::sorted<LessThan>(std::tuple_cat(t1, t2)));
  }

  template <typename... T1s, typename... T2s>
  constexpr auto unzip(std::tuple<std::tuple<T1s, T2s>...> in) {
    return std::tuple{
        tuples::map([](auto pair) { return std::get<0>(pair); }, in),
        tuples::map([](auto pair) { return std::get<1>(pair); }, in)};
  }
}

} // namespace tuples