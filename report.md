# Hypothesis
1. It compiles. Gives you undefined behaviour. Every runs gives different sum.
2. Runs differ because the stack's starting address changes between runs, which changes the bytes that sit past arr's end. 
GDB pinned that address (32767 twice) until I turned randomization off, then the sums varied again. 

# Part A - Raw g++ 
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
GDB looked different from a plain run (32767 stable vs ~29.5k varying) but that was ASLR(Address Space Layout Randomization), not GDB. 
Proof: **setarch -R** on the plain run gave 32782 three times = 15 + 32767, matching GDB's arr[5] exactly. With the address fixed, both builds read the same bytes. 

slice.cpp:15 is the bad read — sum += arr[i] with i=5. slice.cpp:6 is where arr[5] was declared. Line 12 appears in the GDB trace only because break summer lands on the first executable statement (int sum{};); no memory violation happens there.

## Part B - CMake Builds
1. cmake --preset debug && cmake --build build -> build/slice exists ---- 2026-12-10 10:53:49 PM
2. Run 1 (./build/slice) ---- 2026-12-10 10:54:59 PM ---- Sum:32188
3. Run 2 (./build/slice) ---- 2026-12-10 10:55:47 PM ---- Sum:31173
4. Run 3 (./build/slice) ---- 2026-12-10 10:56:05 PM ---- Sum:29048
**Note:** setarch $(uname -m) -R disable ASLR.
5. Run 1 (setarch $(uname -m) -R ./build/slice) ---- 2026-12-10 10:57:57 PM ---- Sum:32782
6. Run 2 (setarch $(uname -m) -R ./build/slice) ---- 2026-12-10 10:58:29 PM ---- Sum:32782
7. Run 3 (setarch $(uname -m) -R ./build/slice) ---- 2026-12-10 10:58:47 PM ---- Sum:32782
8. cmake --preset asan  && cmake --build build-asan ---- 2026-12-10 11:29:33 PM
9. ./build-asan/slice ---- 2026-12-10 11:30:34 PM
10. cat build-asan/CMakeFiles/slice.dir/flags.make ---- 2026-12-10 11:33:17 PM
# CMAKE generated file: DO NOT EDIT!
# Generated by "Unix Makefiles" Generator, CMake Version 3.28

# compile CXX with /usr/bin/c++
CXX_DEFINES =

CXX_INCLUDES =

CXX_FLAGS = -fsanitize=address -fno-omit-frame-pointer -g


## ASan Report ---- 2026-12-10 11:31:17 PM

=================================================================
==884==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x7b4925600034 at pc 0x558ee96a1593 bp 0x7ffdce8436e0 sp 0x7ffdce8436d0
READ of size 4 at 0x7b4925600034 thread T0
    #0 0x558ee96a1592 in summer(int*, int) /home/yagy/projects-8month/slice-lab/slice.cpp:15
    #1 0x558ee96a1469 in main /home/yagy/projects-8month/slice-lab/slice.cpp:7
    #2 0x7b492762a1c9 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:58
    #3 0x7b492762a28a in __libc_start_main_impl ../csu/libc-start.c:360
    #4 0x558ee96a11c4 in _start (/home/yagy/projects-8month/slice-lab/build-asan/slice+0x11c4) (BuildId: f63dc0562dfa9a1e3b89e66baf0b70992cf23c22)

Address 0x7b4925600034 is located in stack of thread T0 at offset 52 in frame
    #0 0x558ee96a1298 in main /home/yagy/projects-8month/slice-lab/slice.cpp:5

  This frame has 1 object(s):
    [32, 52) 'arr' (line 6) <== Memory access at offset 52 overflows this variable
HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
      (longjmp and C++ exceptions *are* supported)
SUMMARY: AddressSanitizer: stack-buffer-overflow /home/yagy/projects-8month/slice-lab/slice.cpp:15 in summer(int*, int)
Shadow bytes around the buggy address:
  0x7b49255ffd80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b49255ffe00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b49255ffe80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b49255fff00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b49255fff80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
=>0x7b4925600000: f1 f1 f1 f1 00 00[04]f3 f3 f3 f3 f3 00 00 00 00
  0x7b4925600080: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b4925600100: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b4925600180: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b4925600200: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x7b4925600280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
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
==884==ABORTING

## ASan/LSan vs Valgrind Memcheck

ASan (AddressSanitizer) catches out-of-bounds and use-after-free bugs directly, while LeakSanitizer (LSan) is what catches memory leaks. Valgrind runs your unmodified binary on a simulated CPU and checks every memory access.

1. g++ -O1 -g -fsanitize=address,undefined slice.cpp -o slice_asan ---- 2026-12-19 11:46 pm
2. ./slice_asan ---- 2026-12-19 11:49 pm

## ASan/LSan report -- 2026-12-19 11:50 pm

=================================================================
==20004==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x70186d600034 at pc 0x610b89c0e3c8 bp 0x7ffdff313570 sp 0x7ffdff313560
READ of size 4 at 0x70186d600034 thread T0
    #0 0x610b89c0e3c7 in summer(int*, int) /home/yagy/Documents/projects-8month/slice-lab/slice.cpp:15
    #1 0x610b89c0e559 in main /home/yagy/Documents/projects-8month/slice-lab/slice.cpp:7
    #2 0x70186f62a1c9 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:58
    #3 0x70186f62a28a in __libc_start_main_impl ../csu/libc-start.c:360
    #4 0x610b89c0e264 in _start (/home/yagy/Documents/projects-8month/slice-lab/slice_asan+0x2264) (BuildId: 2149c611290906209b7fa3bc802f90656661bf92)

Address 0x70186d600034 is located in stack of thread T0 at offset 52 in frame
    #0 0x610b89c0e40d in main /home/yagy/Documents/projects-8month/slice-lab/slice.cpp:5

  This frame has 1 object(s):
    [32, 52) 'arr' (line 6) <== Memory access at offset 52 overflows this variable
HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
      (longjmp and C++ exceptions *are* supported)
SUMMARY: AddressSanitizer: stack-buffer-overflow /home/yagy/Documents/projects-8month/slice-lab/slice.cpp:15 in summer(int*, int)
Shadow bytes around the buggy address:
  0x70186d5ffd80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d5ffe00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d5ffe80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d5fff00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d5fff80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
=>0x70186d600000: f1 f1 f1 f1 00 00[04]f3 f3 f3 f3 f3 00 00 00 00
  0x70186d600080: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d600100: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d600180: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d600200: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x70186d600280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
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
==20004==ABORTING

-----

## Valgrind Memcheck on the un-sanitized slice binary

1. g++ -O1 -g slice.cpp -o slice_plain ---- 2026-12-19 11:53 pm
2. valgrind --leak-check=full --show-leak-kinds=all ./slice_plain

## Valgrind report -- 2026-12-19 11:54 pm

==21611== Memcheck, a memory error detector
==21611== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==21611== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==21611== Command: ./slice_plain
==21611== 
==21611== Conditional jump or move depends on uninitialised value(s)
==21611==    at 0x49B5A7D: std::ostreambuf_iterator<char, std::char_traits<char> > std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_M_insert_int<long>(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, long) const (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x49C63C1: std::ostream& std::ostream::_M_insert<long>(long) (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x109231: main (slice.cpp:8)
==21611== 
==21611== Use of uninitialised value of size 8
==21611==    at 0x49B595B: ??? (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x49B5AA7: std::ostreambuf_iterator<char, std::char_traits<char> > std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_M_insert_int<long>(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, long) const (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x49C63C1: std::ostream& std::ostream::_M_insert<long>(long) (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x109231: main (slice.cpp:8)
==21611== 
==21611== Conditional jump or move depends on uninitialised value(s)
==21611==    at 0x49B596D: ??? (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x49B5AA7: std::ostreambuf_iterator<char, std::char_traits<char> > std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_M_insert_int<long>(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, long) const (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x49C63C1: std::ostream& std::ostream::_M_insert<long>(long) (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x109231: main (slice.cpp:8)
==21611== 
==21611== Conditional jump or move depends on uninitialised value(s)
==21611==    at 0x49B5ADC: std::ostreambuf_iterator<char, std::char_traits<char> > std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_M_insert_int<long>(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, long) const (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x49C63C1: std::ostream& std::ostream::_M_insert<long>(long) (in /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.33)
==21611==    by 0x109231: main (slice.cpp:8)
==21611== 
Sum:15
==21611== 
==21611== HEAP SUMMARY:
==21611==     in use at exit: 0 bytes in 0 blocks
==21611==   total heap usage: 2 allocs, 2 frees, 74,752 bytes allocated
==21611== 
==21611== All heap blocks were freed -- no leaks are possible
==21611== 
==21611== Use --track-origins=yes to see where uninitialised values come from
==21611== For lists of detected and suppressed errors, rerun with: -s
==21611== ERROR SUMMARY: 6 errors from 4 contexts (suppressed: 0 from 0)

-----

## Commentary on ASan/LSan vs Valgring Memcheck
Personally, I didn't like Valgrind because it doesn't clearly identify the type of error or explain where and how it occurred.

