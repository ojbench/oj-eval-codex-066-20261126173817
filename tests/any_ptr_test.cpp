#include "src.hpp"

#include <cassert>
#include <map>
#include <set>
#include <type_traits>
#include <vector>

struct tracked {
  static int alive;
  int value;
  explicit tracked(int v) : value(v) { ++alive; }
  tracked(const tracked &other) : value(other.value) { ++alive; }
  ~tracked() { --alive; }
};
int tracked::alive = 0;

struct noncopyable {
  int value;
  explicit noncopyable(int v) : value(v) {}
  noncopyable(const noncopyable &) = delete;
};

int main() {
  using sjtu::any_ptr;
  using sjtu::make_any_ptr;
  any_ptr empty;
  any_ptr empty_copy(empty);
  try {
    empty_copy.unwrap<int>();
    assert(false);
  } catch (const std::bad_cast &) {}

  {
    any_ptr a = make_any_ptr<tracked>(7);
    any_ptr b = a;
    assert(tracked::alive == 1);
    b.unwrap<tracked>().value = 9;
    assert(a.unwrap<tracked>().value == 9);
    a = a;
    b = a;
    a = &a.unwrap<tracked>();
    assert(tracked::alive == 1);
    a = new int(4);
    assert(tracked::alive == 1);
    b = empty;
    assert(tracked::alive == 0);
    assert(a.unwrap<int>() == 4);
    try {
      a.unwrap<double>();
      assert(false);
    } catch (const std::bad_cast &) {}
    a = static_cast<int *>(nullptr);
  }
  assert(tracked::alive == 0);

  const any_ptr constant = make_any_ptr(42);
  static_assert(std::is_same<decltype(constant.unwrap<int>()),
                             const int &>::value, "const access");
  assert(constant.unwrap<int>() == 42);
  auto v = make_any_ptr<std::vector<int>>(1, 2, 3);
  assert((v.unwrap<std::vector<int>>() == std::vector<int>{1, 2, 3}));
  auto m = make_any_ptr<std::map<int, int>>({{1, 2}, {3, 4}});
  assert((m.unwrap<std::map<int, int>>().at(3) == 4));
  auto s = make_any_ptr<std::set<int>>({3, 2, 2});
  assert(s.unwrap<std::set<int>>().size() == 2);
  auto zero = make_any_ptr<std::vector<int>>();
  assert(zero.unwrap<std::vector<int>>().empty());
  auto text = make_any_ptr("Hello, World!");
  assert(text.unwrap<std::string>() == "Hello, World!");
  auto unique = make_any_ptr<noncopyable>(5);
  assert(unique.unwrap<noncopyable>().value == 5);

  // Assignment can destroy the object containing the source any_ptr.
  any_ptr outer(new any_ptr(make_any_ptr(8)));
  outer = outer.unwrap<any_ptr>();
  assert(outer.unwrap<int>() == 8);
}
