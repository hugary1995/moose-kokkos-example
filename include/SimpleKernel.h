#pragma once

#include "KernelBase.h"

class SimpleKernelImpl : public KernelBase {
public:
  // host constructor
  SimpleKernelImpl(double coef);

  KOKKOS_FUNCTION
  double compute(int qp) const;

protected:
  double _coef;
};

KOKKOS_INLINE_FUNCTION
double SimpleKernelImpl::compute(int qp) const { return qp * _coef; }

using SimpleKernel = Residual<SimpleKernelImpl>;
