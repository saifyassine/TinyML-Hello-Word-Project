#include <TensorFlowLite.h>

#include "constants.h"

const int kInferencesPerCycle = 100;  // Number of inferences per cycle
const float kXrange = 2 * 3.14;  // 2π