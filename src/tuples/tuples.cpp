export module dwhipp.cpp_utils.tuples;

import :concepts;
import :contains;
import :flatten;
import :index_of;
import :map;
import :reduce;
import :partition;
import :sort;
import :truncate;
import :visit_index;
import :queue_ops;
import :zip;

export namespace dwhipp::cpp_utils {

namespace tuples {
  using ::tuples::index_of;
  using ::tuples::contains_match;
  using ::tuples::contains_type;
  using ::tuples::contains_value;
  using ::tuples::contains_equivalent_type;

  using ::tuples::flatten;

  using ::tuples::map;

  using ::tuples::Associative;
  using ::tuples::Monoid;
  using ::tuples::reduce;

  using ::tuples::partition;
  using ::tuples::grep;

  using ::tuples::push_front;
  using ::tuples::push_back;
  using ::tuples::pop_front;
  using ::tuples::pop_back;
  using ::tuples::front;
  using ::tuples::back;
  using ::tuples::empty;

  using ::tuples::sorted;
  using ::tuples::swaps_parity;

  using ::tuples::truncate;
  using ::tuples::drop_front;

  using ::tuples::visit_index;

  using ::tuples::zip;
  using ::tuples::unzip;
}

}