#pragma once

#include <Kokkos_Core.hpp>

template <typename KernelT> struct KernelResidualAdaptor {
  KernelT kernel;
  KOKKOS_INLINE_FUNCTION void operator()(int qp, double &r) const {
    r += kernel.compute(qp);
  }
};

struct ResidualBase {
  virtual ~ResidualBase() = default;
  // Some sort of loop
  virtual double reduce(int nqp) = 0;
};

template <typename KernelT> struct Residual : ResidualBase {
  Residual(KernelT k) : kernel(std::move(k)) {}
  KernelT kernel;

  double reduce(int nqp) override {
    double r = 0.0;
    Kokkos::parallel_reduce(nqp, KernelResidualAdaptor<KernelT>{kernel}, r);
    return r;
  }
};
