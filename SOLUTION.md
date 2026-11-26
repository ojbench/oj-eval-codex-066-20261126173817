# any_ptr solution

`src.hpp` implements the assignment's header-only interface. A polymorphic
control block records the reference count, while its typed subclass owns and
deletes the original pointer. Copies share the control block; the last owner
destroys it. Checked casts reject empty pointers and mismatched types with
`std::bad_cast`. Const owners expose const references.

Assignment retains the new owner before releasing the previous one. Raw-pointer
construction cleans up the transferred pointer if control-block allocation
fails. Factory overloads support copied values, brace construction, container
initializer lists, and string literals.

Pointer operations take O(1) time and each ownership group uses O(1) bookkeeping
space, excluding the stored object's construction and destruction costs.
As with ordinary reference counting, ownership cycles are not collected.

## Validation

Run `cmake -S . -B build`, `cmake --build build`, and
`ctest --test-dir build --output-on-failure` for the local regression suite.
Both attachment examples also pass. The regression suite passes with GCC 13
under AddressSanitizer and UndefinedBehaviorSanitizer in C++11 mode.

The advertised `data_test` directory is absent. The attachment contains two
examples and the starter header. The live problem API accepts `cpp` submissions;
submit `src.hpp` so the judge can compile it with its own test drivers. The local
CMake executable is a regression-test driver, not an input-processing solution.
The supplied client's missing `submit_code` method was restored to enable its
documented submission command.

## Online judge result

- Submission: `879514` (problem `2090`, language `cpp`).
- Submitted implementation commit: `7a037f286bce3f2f80e4f91847ba34b129f9b37a`.
- Result: **Accepted, 100/100**, all five groups passed (20 points each).
- Attempts used: **1 of 5**.
- The remote commit was verified before submission. No repository changes or
  pushes were made while judging was in progress.
