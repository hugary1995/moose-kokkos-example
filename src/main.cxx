#include "AnotherKernel.h"
#include "Residual.h"
#include "SimpleKernel.h"
#include <Kokkos_Core.hpp>
#include <memory>

int main(int argc, char **argv) {
  // Maintain a list of kernels
  std::vector<std::unique_ptr<ResidualBase>> kernels;

  // Deserialize a kernel from input file
  // Most importantly, the dispatching is done here on the host
  auto kernel1 = std::make_unique<SimpleKernel>(SimpleKernelImpl{1.0});
  auto kernel2 = std::make_unique<AnotherKernel>(AnotherKernelImpl{2.0, 3.0});
  kernels.push_back(std::move(kernel1));
  kernels.push_back(std::move(kernel2));

  Kokkos::initialize(argc, argv);
  {
    int nqp = 10;
    double r = 0.0;
    for (const auto &k : kernels)
      r += k->reduce(nqp);
    Kokkos::printf("Residual: %f\n", r);
  }
  Kokkos::finalize();
  return 0;
}
