#include <cnt_toolkit/Modulus.hpp>

namespace cnt_toolkit {

Modulus::Modulus(num value) noexcept : value_(value < 2 ? MOD : value) {
  is_prime_ = true;
  for (num i = 2; i * i < value && !is_prime_; i++) {
    if (value % i == 0) {
      is_prime_ = false;
      minimum_divisor_ = i;
    }
  }
  if (is_prime_)
    minimum_divisor_ = value_;
}

num Modulus::value() const { return value_; }
bool Modulus::is_prime() const { return is_prime_; }
num Modulus::minimum_divisor() const { return minimum_divisor_; }

} // namespace cnt_toolkit
