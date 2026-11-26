#ifndef SRC_HPP
#define SRC_HPP

#include <initializer_list>
#include <stdexcept>
#include <string>
#include <typeinfo>

namespace sjtu {

class any_ptr {
  struct control_block {
    decltype(sizeof(0)) references = 1;
    virtual ~control_block() = default;
  };

  template <class T> struct typed_block final : control_block {
    T *value;
    explicit typed_block(T *ptr) : value(ptr) {}
    ~typed_block() override { delete value; }
  };

  control_block *block_ = nullptr;

  void release() noexcept {
    if (block_ && --block_->references == 0) delete block_;
  }

  void swap(any_ptr &other) noexcept {
    control_block *old = block_;
    block_ = other.block_;
    other.block_ = old;
  }

 public:
  any_ptr() noexcept = default;

  any_ptr(const any_ptr &other) noexcept : block_(other.block_) {
    if (block_) ++block_->references;
  }

  template <class T> any_ptr(T *ptr) {
    if (!ptr) return;
    try {
      block_ = new typed_block<T>(ptr);
    } catch (...) {
      delete ptr;
      throw;
    }
  }

  ~any_ptr() { release(); }

  any_ptr &operator=(const any_ptr &other) noexcept {
    // Retain the incoming object before releasing the old owner, even if
    // other itself lives inside the currently owned object.
    any_ptr replacement(other);
    swap(replacement);
    return *this;
  }

  template <class T> any_ptr &operator=(T *ptr) {
    auto *current = dynamic_cast<typed_block<T> *>(block_);
    if (current && current->value == ptr) return *this;
    any_ptr replacement(ptr);
    swap(replacement);
    return *this;
  }

  template <class T> T &unwrap() {
    auto *typed = dynamic_cast<typed_block<T> *>(block_);
    if (!typed) throw std::bad_cast();
    return *typed->value;
  }

  template <class T> const T &unwrap() const {
    auto *typed = dynamic_cast<const typed_block<T> *>(block_);
    if (!typed) throw std::bad_cast();
    return *typed->value;
  }
};

template <class T> any_ptr make_any_ptr(const T &value) {
  return any_ptr(new T(value));
}

// Brace construction gives containers their element-list semantics.
template <class T, class... Args> any_ptr make_any_ptr(Args &&...args) {
  return any_ptr(new T{static_cast<Args &&>(args)...});
}

template <class T>
any_ptr make_any_ptr(std::initializer_list<typename T::value_type> values) {
  return any_ptr(new T(values));
}

template <decltype(sizeof(0)) N>
any_ptr make_any_ptr(const char (&value)[N]) {
  return any_ptr(new std::string(value));
}

}  // namespace sjtu

#endif
