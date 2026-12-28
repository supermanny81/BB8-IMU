#include <cassert>
#include "BalanceSample.h"

int main() {
  BalanceSample s;
  assert(!s.fresh(0));
  assert(s.update(0, 1,0,0,0));
  assert(s.pitch == 0 && s.roll == 0);
  assert(s.fresh(49) && !s.fresh(50));
  assert(s.update(UINT32_MAX-4, .9659258f,.258819f,0,0));
  assert(s.fresh(2) && !s.fresh(45));
  assert(fabsf(s.roll - 30) < .01 && s.pitch == 0);
  assert(s.update(100, .9659258f,0,.258819f,0));
  assert(fabsf(s.pitch + 30) < .01 && s.roll == 0);
  assert(!s.update(101, 0,0,0,0) && !s.fresh(101));
  assert(!s.update(102, NAN,0,0,0));
  assert(!s.update(103, 0,1,0,0));
}
