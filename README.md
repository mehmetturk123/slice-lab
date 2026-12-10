# slice-lab

An experimental C++ lab investigating **stack-buffer-overflow**, **undefined behavior (UB)**, and the effects of **Address Space Layout Randomization (ASLR)** using GDB, AddressSanitizer (ASan), and CMake presets.

---

## Overview & Hypothesis

This project examines an out-of-bounds read on a stack-allocated integer array (`int arr[5]`) passed to a `summer()` function that iterates up to index `5` (`i < 6`).

### Initial Hypothesis
1. **Compilation & UB:** The code compiles cleanly without errors, triggering undefined behavior at runtime and producing a different sum on every execution.
2. **Role of ASLR:** Sums vary across runs because ASLR shifts the stack's starting address on each execution, altering the uninitialized/adjacent stack bytes sitting past the end of `arr`.
3. **GDB Behavior:** GDB disables ASLR by default, pinning the stack address and producing identical out-of-bounds values (`32767` twice) until randomization is explicitly re-enabled.

---

## Key Findings

* **Root Cause (`slice.cpp`):** `arr` is declared on the stack in `main()` (line 6) with 5 elements (`20` bytes total, occupying stack frame offsets `[32, 52)`). In `summer()` (line 15), the loop condition `i < 6` causes a 4-byte out-of-bounds `READ` at offset `52` (`arr[5]`).
* **ASLR Proof:** 
  * Standard runs produced varying sums (`29562`, `29405`, `29601`).
  * Running under GDB (default settings) pinned `arr` to `0x7fffffffd4b0`, consistently reading `32767` at `arr[5]` (yielding `1 + 2 + 3 + 4 + 5 + 32767 = 32782`).
  * Running the raw binary with `setarch $(uname -m) -R` (disabling ASLR) deterministically produced `Sum:32782` across three consecutive runs, proving that GDB's consistent output was caused by ASLR suppression rather than debugger instrumentation.
  * Re-enabling ASLR inside GDB (`set disable-randomization off`) restored varying stack addresses (`0x7fffaec29e20`, `0x7ffcbd16af20`) and varying sums (`32740`, `32065`).

---

## Memory Layout Breakdown (ASan)

AddressSanitizer caught the invalid access immediately (`ERROR: AddressSanitizer: stack-buffer-overflow`):

* **Faulting Instruction:** `READ of size 4` at `slice.cpp:15` (`summer(int*, int)`)
* **Target Object:** `'arr'` declared at `slice.cpp:6`, spanning frame offsets `[32, 52)`

| Element | Frame Byte Offsets | Within `arr` Bounds? |
| :--- | :--- | :--- |
| `arr[0]` | `32` – `35` | Yes |
| `arr[1]` | `36` – `39` | Yes |
| `arr[2]` | `40` – `43` | Yes |
| `arr[3]` | `44` – `47` | Yes |
| `arr[4]` | `48` – `51` | Yes |
| **`arr[5]`** | **`52` – `55`** | **No (Stack Right Redzone `f3`)** |

---

## Build & Reproduce

### 1. CMake Presets (Recommended)

#### Debug Build & ASLR Testing
```bash
cmake --preset debug
cmake --build build

# Standard runs (ASLR enabled -> varying sums)
./build/slice

# Deterministic runs (ASLR disabled -> consistent sum: 32782)
setarch $(uname -m) -R ./build/slice
```

#### AddressSanitizer (ASan) Build
Compiles with `-fsanitize=address -fno-omit-frame-pointer -g`:
```bash
cmake --preset asan
cmake --build build-asan

# Triggers immediate stack-buffer-overflow abort
./build-asan/slice
```

### 2. Manual `g++` Compilation & GDB Inspection

```bash
# Compile raw debug binary and ASan binary
g++ -g -O0 slice.cpp -o slice
g++ -g -O0 -fsanitize=address -fno-omit-frame-pointer slice.cpp -o slice_asan
```

Inspecting stack memory in GDB:
```bash
gdb ./slice
(gdb) break summer
(gdb) run
(gdb) x/6dw arr
# 0x7fffffffd4b0: 1   2   3   4
# 0x7fffffffd4c0: 5   32767

# To re-enable ASLR inside GDB:
(gdb) set disable-randomization off
(gdb) run
```

---

## Lab Log Summary

| Environment | Command | ASLR State | Observed Output |
| :--- | :--- | :--- | :--- |
| Raw `g++` | `./slice` | Enabled | `29562`, `29405`, `29601` |
| GDB (Default) | `gdb ./slice` | Disabled | `arr[5] = 32767` (twice) |
| GDB (ASLR On) | `disable-randomization off` | Enabled | `Sum:32740`, `Sum:32065` |
| CMake Debug | `./build/slice` | Enabled | `32188`, `31173`, `29048` |
| CMake Debug | `setarch $(uname -m) -R ./build/slice` | Disabled | `Sum:32782` (3x) |
| CMake ASan | `./build-asan/slice` | Enabled | `ABORTING` (`READ of size 4` at offset `52`) |
