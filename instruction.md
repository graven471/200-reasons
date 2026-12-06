# Project Instructions

This repository contains independent C23 programming problems, organized by category. Each problem is compiled into its own test executable using Meson, Ninja, and Unity.

## Prerequisites

- C23-capable C compiler (Clang or GCC)
- Meson
- Ninja
- Git
- Unity (vendored under `external/unity`)

After cloning the repository, initialize its submodules if Unity is installed as a submodule:

```sh
git submodule update --init --recursive
```

## Directory structure

```text
200-problems/
├── external/
│   └── unity/
├── include/                     # Shared headers, if needed
├── problems/
│   └── sequences/
│       ├── 001-max-min/
│       │   ├── solution.h
│       │   ├── solution.c
│       │   ├── test.c
│       │   └── README.md        # Optional problem description
│       └── meson.build
├── build/                       # Generated; do not commit
├── meson.build
└── instruction.md
```

Use zero-padded problem IDs (`001`, `002`, …) and descriptive kebab-case names. Keep original IDs unique across categories. Each problem should be independently compilable and testable.

## Build configuration

Run all commands from the repository root.

Configure a fresh build:

```sh
meson setup build
```

To explicitly select Clang and enable sanitizers in a fresh build:

```sh
CC=clang meson setup build -Db_sanitize=address,undefined -Db_lundef=false
```

For an existing Clang build directory, enable sanitizers without recreating it:

```sh
meson configure build -Db_sanitize=address,undefined -Db_lundef=false
```

Compile without running tests:

```sh
meson compile -C build
```

Meson automatically regenerates the build configuration when tracked `meson.build` files change.

## Add a new problem

The following example adds `002-reverse` to the `sequences` category. Adapt the ID and category to the actual problem list.

### 1. Create the directory

```sh
mkdir -p problems/sequences/002-reverse
```

### 2. Declare the interface

`problems/sequences/002-reverse/solution.h`:

```c
#ifndef PROBLEM_002_REVERSE_H
#define PROBLEM_002_REVERSE_H

#include <stddef.h>

void reverse(int *values, size_t count);

#endif
```

### 3. Implement the solution

`problems/sequences/002-reverse/solution.c`:

```c
#include "solution.h"

void reverse(int *values, size_t count)
{
    for (size_t i = 0; i < count / 2; ++i) {
        size_t j = count - 1 - i;
        int tmp = values[i];
        values[i] = values[j];
        values[j] = tmp;
    }
}
```

The caller must supply a valid array of at least `count` elements when `count > 0`. A null pointer is allowed when `count == 0`.

### 4. Write correctness tests

`problems/sequences/002-reverse/test.c`:

```c
#include "unity.h"
#include "solution.h"

void setUp(void) {}
void tearDown(void) {}

static void test_reverse_even(void)
{
    int values[] = {1, 2, 3, 4};
    const int expected[] = {4, 3, 2, 1};

    reverse(values, 4);
    TEST_ASSERT_EQUAL_INT_ARRAY(expected, values, 4);
}

static void test_reverse_odd(void)
{
    int values[] = {1, 2, 3};
    const int expected[] = {3, 2, 1};

    reverse(values, 3);
    TEST_ASSERT_EQUAL_INT_ARRAY(expected, values, 3);
}

static void test_reverse_single(void)
{
    int value = 42;
    reverse(&value, 1);
    TEST_ASSERT_EQUAL_INT(42, value);
}

static void test_reverse_empty(void)
{
    reverse(NULL, 0);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_reverse_even);
    RUN_TEST(test_reverse_odd);
    RUN_TEST(test_reverse_single);
    RUN_TEST(test_reverse_empty);
    return UNITY_END();
}
```

Every independent test executable needs exactly one `main()`. Unity also expects `setUp()` and `tearDown()` in this configuration. Returning `UNITY_END()` propagates failures to Meson via the process exit status.

### 5. Register the problem with Meson

Add the directory name to the existing list in `problems/sequences/meson.build`:

```meson
problems = [
  '001-max-min',
  '002-reverse',
]

foreach p : problems
  exe = executable(
    p,
    [p / 'solution.c', p / 'test.c'],
    dependencies: unity_dep,
  )

  test(p, exe, suite: 'sequences')
endforeach
```

Do not duplicate the loop if it already exists. Preserve any additional problems already registered in the list.

### 6. Run the new tests

```sh
meson test -C build 002-reverse --print-errorlogs
```

## Add a new category

For example, to add `strings`:

1. Create `problems/strings/` and its first problem directory.
2. Create `problems/strings/meson.build` using the same loop shown above, with its own problem list and `suite: 'strings'`.
3. Add `subdir('problems/strings')` to the root `meson.build`, after the Unity dependency is defined.
4. Run `meson test -C build --suite strings`.

The root build file should define Unity once and share it with every category. The following is a minimal reference configuration, not a replacement for an existing build file:

```meson
project('200-problems', 'c',
  version: '0.1.0',
  default_options: ['c_std=c23', 'warning_level=3'],
)

unity_inc = include_directories('external/unity/src')
unity = static_library('unity',
  'external/unity/src/unity.c',
  include_directories: unity_inc,
)
unity_dep = declare_dependency(
  link_with: unity,
  include_directories: unity_inc,
)

subdir('problems/sequences')
# subdir('problems/strings')
```

## Run tests

| Command | Purpose |
| --- | --- |
| `meson test -C build` | Run every registered problem |
| `meson test -C build --print-errorlogs` | Run all tests and print failure output |
| `meson test -C build 001-max-min` | Run one problem |
| `meson test -C build --suite sequences` | Run one category |
| `meson test -C build --list` | List registered tests |
| `meson test -C build -v` | Show detailed Unity output |
| `meson test -C build --repeat 100` | Repeat tests (not randomized by itself) |
| `meson test -C build --gdb 001-max-min` | Debug a problem using GDB |
| `meson test -C build --no-rebuild` | Run previously compiled executables |

Test logs are stored under `build/meson-logs/`, including `testlog.txt`.

To run a compiled test executable directly:

```sh
./build/problems/sequences/001-max-min
```

Direct execution does not rebuild modified sources or apply Meson's test-runner environment.

## Correctness guidelines

For each algorithm, test applicable cases:

- Typical valid inputs and known expected outputs.
- Empty and single-element inputs, when allowed by the contract.
- Duplicate values, all-equal values, negative values, and zero.
- Already sorted and reverse-sorted sequences.
- Boundary values such as `INT_MIN` and `INT_MAX` where valid.
- Invalid inputs only if the interface explicitly defines their behavior.
- Mutation, output lengths, and preservation of required invariants.

For more complex algorithms, compare results against a simple reference implementation using reproducible randomized inputs. Record the random seed on failure. Sanitizers detect many runtime violations but do not prove correctness or absence of undefined behavior.

Common Unity assertions:

```c
TEST_ASSERT_EQUAL_INT(expected, actual);
TEST_ASSERT_EQUAL_UINT(expected, actual);
TEST_ASSERT_EQUAL_INT_ARRAY(expected, actual, count);
TEST_ASSERT_EQUAL_STRING(expected, actual);
TEST_ASSERT_TRUE(condition);
TEST_ASSERT_NULL(pointer);
TEST_ASSERT_NOT_NULL(pointer);
```

## Troubleshooting

| Symptom | Action |
| --- | --- |
| `undefined reference to main` | Ensure the problem's `test.c` defines `main()` and is included in the executable sources. |
| Undefined `setUp` or `tearDown` | Define both functions in `test.c`. |
| `unity.h` not found | Verify the Unity submodule and the `unity_dep` include directory. |
| Test not found | Verify the problem is listed in its category build file and the category is registered at the root. Use `meson test -C build --list`. |
| Clang sanitizer warning involving `b_lundef` | Run `meson configure build -Db_lundef=false`. This does not fix a missing `main()` symbol. |
| Sanitizer runtime missing | Install the compiler's matching sanitizer runtime or select a compiler with that runtime available. |

To disable sanitizers in an existing build:

```sh
meson configure build -Db_sanitize=none -Db_lundef=true
```

## Repository conventions

- Keep each solution independent; avoid linking unrelated problem implementations into a single executable.
- Keep declarations in `solution.h`, implementation in `solution.c`, and tests in `test.c`.
- Use `static` for translation-unit-local helpers.
- Document problem constraints, algorithm approach, and time/space complexity in the optional problem README.
- Put only reusable utilities in shared directories.
- Do not commit generated build artifacts or clangd caches. Suggested `.gitignore` entries: `/build/`, `/.cache/`.
- Run the complete test suite before committing a solution.

