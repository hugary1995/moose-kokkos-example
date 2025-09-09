#include "AnotherKernel.h"

AnotherKernelImpl::AnotherKernelImpl(double coef1, double coef2)
    : SimpleKernelImpl(coef1), _coef2(coef2) {}
