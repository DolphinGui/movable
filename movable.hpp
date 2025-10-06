#pragma once

#include <utility>
#if __cplusplus >= 202002L
#include <concepts>
#define DEFAULT_CONTRUCTABLE std::default_initializable
#else
#define DEFAULT_CONTRUCTABLE typename
#endif

namespace mtx {
template <DEFAULT_CONTRUCTABLE T> struct Movable {
  constexpr Movable() noexcept(ctor_noexcept) = default;
  constexpr Movable(T &&object) : inner(object) {}
  // This will get deleted by the compiler if there's no copy constructor
  constexpr Movable(Movable const &) = default;
  constexpr Movable(Movable &&m) : inner(m.inner) { m.inner = {}; }

  // copy and swap
  constexpr Movable &operator=(Movable m) {
    swap(*this, m);
    return *this;
  }

  constexpr T &operator*() noexcept { return inner; }
  constexpr T const &operator*() const noexcept { return inner; }

  constexpr T *operator->() noexcept { return inner; }
  constexpr T const *operator->() const noexcept { return inner; }

  operator T() const noexcept { return inner; }
  operator T &() noexcept { return inner; }
  operator T const &() const noexcept { return inner; }

  friend void swap(Movable a, Movable b) {
    T tmp = std::move(a.inner);
    a.inner = std::move(b.inner);
    b.inner = std::move(tmp);
  }

private:
  static constexpr bool ctor_noexcept = noexcept(T(std::declval<T>()));
  static constexpr bool copy_noexcept = noexcept(T(std::declval<T const &>()));
  T inner;
};
} // namespace mtx
