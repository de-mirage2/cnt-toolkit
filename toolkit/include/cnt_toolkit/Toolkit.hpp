#pragma once

#ifndef TOOLKIT_HPP
#define TOOLKIT_HPP

#include "Modulus.hpp"
#include <vector>

namespace cnt_toolkit {

class CNTToolkit {
private:
  Modulus mod_;

  std::vector<num> fact_;
  std::vector<num> ifact_;

  unsigned int fact_n_;
  unsigned int ifact_n_;

  void ensure_factorials_(unsigned int n);

  [[nodiscard]] num normalize_sign(num a) const;
  [[nodiscard]] num unsafe_inverse(num a) const;

  [[nodiscard]] num unsafe_factorial(num a) const;
  [[nodiscard]] num unsafe_inverse_factorial(num a) const;

public:
  // Constructors
  explicit CNTToolkit(num mod) noexcept;
  explicit CNTToolkit() noexcept;

  // Modular arithmetic
  [[nodiscard]] num normalize(num a) const;
  [[nodiscard]] num add(num a, num b) const;
  [[nodiscard]] num subtract(num a, num b) const;
  [[nodiscard]] num multiply(num a, num b) const;
  [[nodiscard]] num divide(num a, num b) const;
  [[nodiscard]] num exponentiate(num a, num e) const;
  [[nodiscard]] num inverse(num a) const;
  [[nodiscard]] bool is_invertible(num a) const;

  // Combinatorics
  [[nodiscard]] num factorial(num n);
  [[nodiscard]] num inverse_factorial(num n);
  [[nodiscard]] num combinations(num n, num r);
  [[nodiscard]] num permutations(num n, num r);
  [[nodiscard]] num multichoose(num n, num r);
  [[nodiscard]] num multinomial(num n, std::vector<num> r);

  // Number theory
  [[nodiscard]] static bool is_prime(num n);
  [[nodiscard]] bool are_coprime(num a, num b) const;
  [[nodiscard]] num gcd(num a, num b) const;
  [[nodiscard]] num lcm(num a, num b) const;
  [[nodiscard]] static num phi(num n);
};

} // namespace cnt_toolkit

#endif
