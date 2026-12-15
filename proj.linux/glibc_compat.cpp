// Compatibility shims for prebuilt Cocos2d-x 4.0 libraries (e.g. chipmunk).
// They were built against glibc < 2.31 and reference the removed *_finite
// math symbols. These wrappers forward to the standard math functions.
#include <cmath>

extern "C" {
float __powf_finite(float x, float y) { return std::pow(x, y); }
float __expf_finite(float x) { return std::exp(x); }
float __logf_finite(float x) { return std::log(x); }
float __acosf_finite(float x) { return std::acos(x); }
float __asinf_finite(float x) { return std::asin(x); }
float __atan2f_finite(float y, float x) { return std::atan2(y, x); }
float __sqrtf_finite(float x) { return std::sqrt(x); }
double __pow_finite(double x, double y) { return std::pow(x, y); }
double __exp_finite(double x) { return std::exp(x); }
double __log_finite(double x) { return std::log(x); }
double __acos_finite(double x) { return std::acos(x); }
double __asin_finite(double x) { return std::asin(x); }
double __atan2_finite(double y, double x) { return std::atan2(y, x); }
double __sqrt_finite(double x) { return std::sqrt(x); }
}
