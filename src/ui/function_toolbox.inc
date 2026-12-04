/* Example arguments are editable after insertion. The first argument is selected. */
typedef struct { const char *name, *example; } FunctionItem;
typedef struct { const char *name; const FunctionItem *items; int count; } FunctionGroup;
static const FunctionItem analysis_tools[] = {
    {"Derivative at a point", "slope(x^2,3)"},
    {"Definite integral", "integral(x^2,0,2)"},
    {"Sum over integer x", "sum(x^2,1,5)"},
    {"Product over integer x", "prod(x,1,5)"},
    {"Logarithm, base 10", "log(100)"},
    {"Logarithm with a base", "logb(8,2)"},
    {"Natural logarithm", "ln(e)"},
    {"Exponential", "exp(2)"},
    {"Square root", "sqrt(9)"},
    {"Cube root", "cbrt(27)"},
    {"Nth root", "root(32,5)"},
    {"Power", "(2)^(3)"},
    {"Square", "(3)^2"},
    {"Reciprocal", "(2)^(-1)"},
};
static const FunctionItem probability_tools[] = {
    {"Percentage", "(20)%"},
    {"Factorial", "(5)!"},
    {"Permutations (nPr)", "npr(8,3)"},
    {"Combinations (nCr)", "ncr(8,3)"},
    {"Random number", "rand()"},
    {"Random integer (inclusive)", "randint(1,6)"},
};
static const FunctionItem numeric_tools[] = {
    {"Absolute value", "abs(-3)"},
    {"Round to decimal places", "round(1.2345,2)"},
    {"Floor", "floor(2.7)"},
    {"Ceiling", "ceil(2.7)"},
    {"Integer part", "int(-2.7)"},
    {"Fractional part", "frac(2.7)"},
    {"Remainder", "mod(17,5)"},
    {"Highest common factor", "gcd(18,24)"},
    {"Lowest common multiple", "lcm(18,24)"},
    {"Minimum", "min(3,5)"},
    {"Maximum", "max(3,5)"},
    {"Recurring decimal (whole, block, digits)", "rec(0,27,2)"},
};
static const FunctionItem trig_tools[] = {
    {"Sine", "sin(30)"}, {"Cosine", "cos(60)"}, {"Tangent", "tan(45)"},
    {"Inverse sine", "asin(0.5)"}, {"Inverse cosine", "acos(0.5)"}, {"Inverse tangent", "atan(1)"},
    {"Hyperbolic sine", "sinh(1)"}, {"Hyperbolic cosine", "cosh(1)"}, {"Hyperbolic tangent", "tanh(1)"},
    {"Inverse hyperbolic sine", "asinh(1)"}, {"Inverse hyperbolic cosine", "acosh(2)"},
    {"Inverse hyperbolic tangent", "atanh(0.5)"},
};
static const FunctionItem angle_tools[] = {
    {"Input from degrees", "deg(45)"}, {"Input from radians", "rad(pi/4)"},
    {"Input from gradians", "grad(50)"}, {"Degrees, minutes, seconds", "dms(30,15,0)"},
    {"Rectangular to polar: radius", "hypot(3,4)"}, {"Rectangular to polar: angle", "angle(3,4)"},
    {"Polar to rectangular: x", "rectx(5,30)"}, {"Polar to rectangular: y", "recty(5,30)"},
};
static const FunctionItem distribution_tools[] = {
    {"Binomial probability P(X = k)", "binom(12,3,0.2)"},
    {"Binomial cumulative P(X <= k)", "binomcdf(12,3,0.2)"},
    {"Binomial upper tail P(X >= k)", "1-binomcdf(12,2,0.2)"},
    {"Binomial probability in an interval", "binomcdf(12,5,0.2)-binomcdf(12,2,0.2)"},
    {"Normal density (x, mean, SD)", "npdf(115,100,15)"},
    {"Normal cumulative P(X <= x)", "ncdf(115,100,15)"},
    {"Normal probability in an interval", "ncdf(115,100,15)-ncdf(85,100,15)"},
    {"Inverse normal (area, mean, SD)", "invnorm(0.975,100,15)"},
    {"Poisson probability P(X = k)", "poisson(3,2)"},
    {"Poisson cumulative P(X <= k)", "poissoncdf(3,2)"},
};
static const FunctionItem symbol_tools[] = {
    {"Previous answer", NULL},
    {"Pi", "pi"}, {"Euler's number", "e"},
    {"Giga (10^9)", "10^9"}, {"Mega (10^6)", "10^6"}, {"Kilo (10^3)", "10^3"},
    {"Milli (10^-3)", "10^(-3)"}, {"Micro (10^-6)", "10^(-6)"}, {"Nano (10^-9)", "10^(-9)"},
    {"Tera (10^12)", "10^12"}, {"Peta (10^15)", "10^15"},
    {"Pico (10^-12)", "10^(-12)"}, {"Femto (10^-15)", "10^(-15)"},
};
#define FUNCTION_GROUP(name, items) {name, items, sizeof(items)/sizeof(*items)}
static const FunctionGroup function_groups[] = {
    FUNCTION_GROUP("Function analysis and powers", analysis_tools),
    FUNCTION_GROUP("Probability", probability_tools),
    FUNCTION_GROUP("Numeric calculations", numeric_tools),
    FUNCTION_GROUP("Trigonometry and hyperbolic", trig_tools),
    FUNCTION_GROUP("Angles and coordinates", angle_tools),
    FUNCTION_GROUP("Distributions", distribution_tools),
    FUNCTION_GROUP("Constants and powers of ten", symbol_tools),
};
#undef FUNCTION_GROUP
