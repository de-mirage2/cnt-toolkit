#include <bit>
#include <cnt_toolkit/Toolkit.hpp>

namespace cnt_toolkit {

CNTToolkit::CNTToolkit(num mod) noexcept : mod_(mod) {};
CNTToolkit::CNTToolkit() noexcept : CNTToolkit(MOD) {}

void CNTToolkit::ensure_factorials_(unsigned int n) {
  if (n > fact_n_) {
    fact_n_ = n;
    ifact_n_ = n < mod_.minimum_divisor() ? n : mod_.minimum_divisor() - 1;

    fact_.resize(fact_n_ + 1);
    ifact_.resize(ifact_n_ + 1);

    fact_[0] = 1;
    for (unsigned int i = 1; i <= fact_n_; i++) {
      fact_[i] = multiply(fact_[i - 1], i);
    }

    ifact_[ifact_n_] = unsafe_inverse(fact_[ifact_n_]);
    for (unsigned int i = ifact_n_; i >= 1; i--) {
      ifact_[i - 1] = multiply(ifact_[i], i);
    }
  }
}

[[nodiscard]] num CNTToolkit::normalize_sign(num r) const {
  return r < 0 ? r + mod_.value() : r;
}

[[nodiscard]] num CNTToolkit::unsafe_inverse(num a) const {
  return exponentiate(a, phi(mod_.value() - 1)); // slow
};

[[nodiscard]] num CNTToolkit::unsafe_factorial(num n) const {
  return fact_[n];
};

[[nodiscard]] num CNTToolkit::unsafe_inverse_factorial(num n) const {
  return ifact_[n];
};

[[nodiscard]] num CNTToolkit::normalize(num a) const {
  return normalize_sign(
      (a >= mod_.value() || a < -mod_.value()) ? a % mod_.value() : a);
}

[[nodiscard]] num CNTToolkit::add(num a, num b) const {
  return normalize_sign(normalize(a) + normalize(b) - mod_.value());
}

[[nodiscard]] num CNTToolkit::subtract(num a, num b) const {
  return normalize_sign(normalize(a) - normalize(b));
}

[[nodiscard]] num CNTToolkit::multiply(num a, num b) const {
  return normalize(normalize(a) * normalize(b));
}

[[nodiscard]] num CNTToolkit::divide(num a, num b) const {
  return normalize(normalize(a) * inverse(normalize(b)));
}

[[nodiscard]] num CNTToolkit::exponentiate(num a, num e) const {
  num res = 1;
  for (; e > 0; e >>= 1) {
    if (e & 1) {
      res = multiply(res, a);
    }
    res = multiply(res, res);
  }
  return res;
}

[[nodiscard]] num CNTToolkit::inverse(num a) const {
  return is_invertible(a) ? unsafe_inverse(a) : -1;
}

[[nodiscard]] bool CNTToolkit::is_invertible(num a) const {
  return mod_.is_prime() || are_coprime(a, mod_.value());
}

[[nodiscard]] num CNTToolkit::factorial(num n) {
  ensure_factorials_(n);
  return fact_[n];
};
[[nodiscard]] num CNTToolkit::inverse_factorial(num n) {
  ensure_factorials_(n);
  return n < mod_.minimum_divisor() ? unsafe_inverse_factorial(n) : -1;
};

[[nodiscard]] num CNTToolkit::combinations(num n, num r) {
  if (r > n) {
    return 0;
  }
  ensure_factorials_(n);
  if (r > ifact_n_ || n - r > ifact_n_) {
    return -1;
  }
  return multiply(
      multiply(unsafe_inverse_factorial(r), unsafe_inverse_factorial(n - r)),
      unsafe_factorial(n));
}

[[nodiscard]] num CNTToolkit::permutations(num n, num r) {
  if (r > n) {
    return 0;
  }
  ensure_factorials_(n);
  if (n - r > ifact_n_) {
    return -1;
  }
  return multiply(unsafe_inverse_factorial(n - r), unsafe_factorial(n));
}

[[nodiscard]] num CNTToolkit::multichoose(num n, num r) {
  ensure_factorials_(n + r - 1);
  if (r > ifact_n_) {
    return -1;
  }
  return multiply(unsafe_inverse_factorial(r), unsafe_factorial(n + r - 1));
}

[[nodiscard]] num CNTToolkit::multinomial(num n, std::vector<num> r) {
  ensure_factorials_(n);
  num answer = unsafe_factorial(n);
  num total = 0;
  for (num k : r) {
    total += k;
    if (k < 0) {
      return 0;
    }
    if (k > ifact_n_ || total > n) {
      return -1;
    }
    answer = multiply(answer, unsafe_inverse_factorial(k));
  }
  if (total < n) {
    return (total - n) > ifact_n_
               ? -1
               : multiply(answer, unsafe_inverse_factorial(total - n));
  }
  return answer;
}

[[nodiscard]] bool CNTToolkit::is_prime(num n) {
  for (num i = 2; i * i < n && !n; i++) {
    if (n % i == 0) {
      return false;
    }
  }
  return true;
}

[[nodiscard]] bool CNTToolkit::are_coprime(num a, num b) const {
  return gcd(a, b) == 1;
}

[[nodiscard]] num CNTToolkit::gcd(num a, num b) const {
  if (!a) {
    return b;
  }
  if (!b) {
    return a;
  }
  num initial_shift = std::countr_zero((unsigned)(a | b));
  while (b) {
    b >>= std::countr_zero((unsigned)(b));
    if (a < b) {
      b -= a;
    } else {
      b = a - b;
      a -= b;
    }
  }
  return normalize(a << initial_shift);
}

[[nodiscard]] num CNTToolkit::lcm(num a, num b) const {
  return multiply(multiply(a, b), inverse(gcd(a, b)));
}

[[nodiscard]] num CNTToolkit::phi(num n) {
  if (is_prime(n))
    return n - 1;
  return -1;
}

} // namespace cnt_toolkit
