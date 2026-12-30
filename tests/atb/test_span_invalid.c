#include "atb/span/ints.h"

// In C, 20 fits the enum's underlying integer type but is not a direction.
void TestSpanInvalidDirection(void) {
  uint32_t value = 0;
  atb_Span_u32_Shrink(atb_Span_u32_From(&value, 1), 0,
                      (ATB_SPAN_SHRINK_DIR)20);
}

void TestViewInvalidDirection(void) {
  uint32_t value = 0;
  atb_View_u32_Shrink(atb_View_u32_From(&value, 1), 0,
                      (ATB_SPAN_SHRINK_DIR)20);
}
