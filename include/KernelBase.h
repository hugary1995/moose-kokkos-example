#pragma once

#include "Residual.h"
#include <Kokkos_Core.hpp>

class KernelBase {
public:
  virtual ~KernelBase() = default;
};
