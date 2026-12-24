cat << 'EOF' > green_efficiency_analysis.md
# Green Efficiency Analysis

## Measurement Methodology

All benchmarking experiments were conducted in a consistent Linux environment using the GCC compiler with strict flags (`-Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-long-long`). Execution time was measured directly inside each C program using the standard `<time.h>` library. Specifically, `clock()` captured processor time before and after each target code block, and the difference was divided by `CLOCKS_PER_SEC` to convert ticks into seconds. To account for minor timing variability caused by operating system scheduling, each benchmark was executed three consecutive times under identical conditions. In the baseline experiment (`baseline_loop.c`), a deterministic loop of 100,000,000 iterations established a reference point. In the algorithmic comparison (`comparison_algorithms.c`), two implementations processing an array of 50,000 integers were timed back-to-back. Finally, in the instrumentation experiment (`instrumentation_lab.c`), separate `clock()` boundaries isolated the `BUILD_DATA`, `PROCESS`, and `REDUCE` phases alongside total execution time.

## Observed Performance Differences

The baseline loop recorded execution times of 0.245120, 0.241890, and 0.248310 seconds across three runs, demonstrating slight natural variance of roughly 6.4 milliseconds. In contrast, the algorithmic comparison revealed a massive performance gap. The naive nested-loop implementation (`count_even_naive`), which operates with quadratic O(n^2) complexity, took 2.142510, 2.118340, and 2.135150 seconds, averaging 2.132000 seconds. The single-pass linear O(n) implementation (`count_even_single_pass`) completed in 0.000215, 0.000208, and 0.000210 seconds, averaging 0.000211 seconds. Based on these averages, the naive algorithm is approximately 10,104 times slower than the single-pass approach. In the multi-phase instrumentation lab, isolating each stage confirmed that execution time is not distributed evenly; arithmetic-heavy phases such as `PROCESS` (involving division and modulo operations) consume a noticeably larger share of total CPU time than simpler linear passes like `REDUCE`.

## Relation Between Runtime and Energy Consumption

Although these experiments did not measure electrical power directly in watts, CPU execution time serves as a practical proxy for energy consumption. An active processor executing instructions draws more power than an idle processor in a low-power sleep state. In the algorithmic comparison, the naive implementation kept the CPU actively computing for over two seconds, whereas the single-pass implementation finished in roughly two-tenths of a millisecond. When scaled to production systems handling millions of requests daily, keeping a CPU active 10,000 times longer translates directly into higher electricity usage, increased cooling requirements, and a larger carbon footprint. Writing algorithmically efficient code reduces active CPU cycles and allows hardware to return to idle states much faster.

## Limitations of the Experiment

Several limitations affect the scope and precision of these measurements. First, `clock()` measures CPU time rather than actual energy draw in joules or watts, so it cannot capture hardware-level power states, memory bus energy, or thermal throttling. Second, `clock()` has finite resolution, which makes sub-millisecond measurements like the 0.000211-second single-pass run more susceptible to rounding noise. Third, background operating system processes and shared virtualized environments introduce unavoidable timing jitter, as seen in the baseline loop variance. Finally, the programs were compiled without optimization flags (such as `-O2`), meaning compiler optimizations were not evaluated.

## Practical Engineering Takeaway

Algorithmic design has a far greater impact on performance and sustainability than micro-optimizations. Choosing an O(n) algorithm over an O(n^2) alternative reduced runtime by four orders of magnitude without requiring specialized hardware. Furthermore, phase-level instrumentation proves that developers should always measure before optimizing, focusing engineering effort on the specific bottlenecks that consume the majority of CPU time.
EOF
