# Hypothesis
1. It compiles. Gives you undefined behaviour. Every runs gives different sum.
2. Runs differ because the stack's starting address changes between runs, which changes the bytes thatsit past arr's end. GDB pinned that address (32767 twice) until I turned randomization off, thenthe sums varied again. 

# Part A - Raw g++ - First Run
1. g++ -g -O0 slice.cpp -o slice ---- 2026-12-10 Thu 05:59:59 PM
2. It compiled. ---- 2026-12-10 Thu 06:00:13 PM
3. Run 1 (./slice) ---- 2026-12-10 Thu 06:00:54 PM -- Sum:29562
4. Run 2 (./slice) ---- 2026-12-10 Thu 06:01:13 PM -- Sum:294055. Run 3 (./slice) ---- 2026-12-10 Thu 06:01:29 PM -- Sum:29601 
6. g++ -g -O0 -fsanitize=address -fno-omit-frame-pointer slice.cpp -o slice_asan ---- 2026-12-10 Thu 06:03:29 PM
7. Run 1 (./slice_asan) -- 2026-12-10 Thu 06:03:51 PM 
8. gdb ./slice ---- 2026-12-10 06:39:57 PM 
9. gdb report: ---- 2026-12-10 06:47:56 PM

Breakpoint 1, summer (arr=0x7fffffffd4b0, count=5) at slice.cpp:12
12              int sum{};
(gdb) bt
#0  summer (arr=0x7fffffffd4b0, count=5) at slice.cpp:12
#1  0x00005555555551f8 in main () at slice.cpp:7
(gdb) x/6dw arr
0x7fffffffd4b0: 1       2       3       4
0x7fffffffd4c0: 5       32767 

10. gdb ./slice ---- 2026-12-10 06:48:49 PM
11. gdb report: ---- 2026-12-10 06:48:52 PM

Breakpoint 1, summer (arr=0x7fffffffd4b0, count=5) at slice.cpp:12
12              int sum{};
(gdb) bt
#0  summer (arr=0x7fffffffd4b0, count=5) at slice.cpp:12
#1  0x00005555555551f8 in main () at slice.cpp:7
(gdb) x/6dw arr
0x7fffffffd4b0: 1       2       3       4
0x7fffffffd4c0: 5       32767

Note: GDB turns address randomization off by default, that's why i get the same address/result twice.

12. gdb ./slice with disable-randomization off ---- 2026-12-10 07:15:52 PM
13. gdb report: ---- 2026-12-10 07:16:08 PM

**First run:**

Breakpoint 1, summer (arr=0x7fffaec29e20, count=5) at slice.cpp:12
12              int sum{};
(gdb) bt
#0  summer (arr=0x7fffaec29e20, count=5) at slice.cpp:12
#1  0x000063ea034161f8 in main () at slice.cpp:7
(gdb) x/6dw arr
0x7fffaec29e20: 1       2       3       4
0x7fffaec29e30: 5       32725
(gdb) continue
Continuing.
Sum:32740 

**Second run:**

Breakpoint 1, summer (arr=0x7ffcbd16af20, count=5) at slice.cpp:12
12              int sum{};
(gdb) bt
#0  summer (arr=0x7ffcbd16af20, count=5) at slice.cpp:12
#1  0x00005bc2b2cd01f8 in main () at slice.cpp:7
(gdb) x/6dw arr
0x7ffcbd16af20: 1       2       3       4
0x7ffcbd16af30: 5       32050
(gdb) continue
Continuing.
Sum:32065

## ASan Report

=================================================================
==16403==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x70f58a400034 at pc 0x5b19dd227593 bp 0x7fffa6e61a80 sp 0x7fffa6e61a70
READ of size 4 at 0x70f58a400034 thread T0
    #0 0x5b19dd227592 in summer(int*, int) /home/yagy/slice-lab/slice.cpp:15
    #1 0x5b19dd227469 in main /home/yagy/slice-lab/slice.cpp:7
    #2 0x70f58c42a1c9 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:58
    #3 0x70f58c42a28a in __libc_start_main_impl ../csu/libc-start.c:360
    #4 0x5b19dd2271c4 in _start (/home/yagy/slice-lab/slice_asan+0x11c4) (BuildId: 4fe50918a586cfaba015a27e30243c1c8f77c009)

Address 0x70f58a400034 is located in stack of thread T0 at offset 52 in frame
    #0 0x5b19dd227298 in main /home/yagy/slice-lab/slice.cpp:5

  This frame has 1 object(s):
    [32, 52) 'arr' (line 6) <== Memory access at offset 52 overflows this variable
HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
      (longjmp and C++ exceptions *are* supported)
SUMMARY: AddressSanitizer: stack-buffer-overflow /home/yagy/slice-lab/slice.cpp:15 in summer(int*, int)
Shadow bytes around the buggy address:
  0x70f58a3ffd80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a3ffe00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a3ffe80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a3fff00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a3fff80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
=>0x70f58a400000: f1 f1 f1 f1 00 00[04]f3 f3 f3 f3 f3 00 00 00 00
  0x70f58a400080: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a400100: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a400180: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a400200: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70f58a400280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
  Stack mid redzone:       f2
  Stack right redzone:     f3
  Stack after return:      f5
  Stack use after scope:   f8
  Global redzone:          f9
  Global init order:       f6
  Poisoned by user:        f7
  Container overflow:      fc
  Array cookie:            ac
  Intra object redzone:    bb
  ASan internal:           fe
  Left alloca redzone:     ca
  Right alloca redzone:    cb
==16403==ABORTING 

## Analysis of ASan Report

What kind: stack-buffer-overflow. arr is a local variable, so it lives on the stack.
What action: READ of size 4. You read one int past the end; nothing was written there.
Where: slice.cpp:12 is where the bad read happened. line 6 is where the array was declared.

[32, 52) means range of bytes where arr array lives. 
[32 : byte 32 is part of the array, shows start.
52) : byte 52 is **not** part of the array. This is the first byte after it.

Element | Bytes it uses | belongs to arr?
a[0] | 32 to 35 | yes
a[1] | 36 to 39 | yes
a[2] | 40 to 43 | yes
a[3] | 44 to 47 | yes
a[4] | 48 to 51 | yes
a[5] | 52 to 55 | **no**

At the crash, i was 5 because the condition **i < 6** allows it, but the last valid index is 4.

## GDB Report
GDB changes the program's behavior: same source, same flags, different observations. Plain binary sum ~29.5k, GDB sum ~32k. This is a Heisenbug.

slice.cpp:15 is the bad read — sum += arr[i] with i=5. slice.cpp:6 is where arr[5] was declared. Line 12 appears in the GDB trace only because break summer lands on the first executable statement (int sum{};); no memory violation happens there.
