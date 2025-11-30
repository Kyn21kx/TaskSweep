#pragma once

#define FAIL_COND_RET_V(cond, val) \
if (!(cond)) { \
  return val; \
}\ 
