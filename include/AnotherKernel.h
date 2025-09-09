#pragma once

#include "SimpleKernel.h"

class AnotherKernelImpl : public SimpleKernelImpl {
public:
  // host constructor
  AnotherKernelImpl(double coef1, double coef2);

  KOKKOS_FUNCTION
  double compute(int qp) const;

protected:
  double _coef2;
};

KOKKOS_INLINE_FUNCTION
double AnotherKernelImpl::compute(int qp) const {
  return SimpleKernelImpl::compute(qp) - _coef2;
}

using AnotherKernel = Residual<AnotherKernelImpl>;
