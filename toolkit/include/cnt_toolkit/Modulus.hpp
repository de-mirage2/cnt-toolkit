#pragma once

#ifndef MODULUS_HPP
#define MODULUS_HPP

#include "Constants.hpp"

namespace cnt_toolkit {

class Modulus {
private:
  const num value_;
  bool is_prime_;
  num minimum_divisor_;

public:
  explicit Modulus(num value) noexcept;

  num value() const;
  bool is_prime() const;
  num minimum_divisor() const;
};

} // namespace cnt_toolkit

#endif
