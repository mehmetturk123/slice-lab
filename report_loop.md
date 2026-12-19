# Week 2 - Slice Loop Report
All reported measurements were obtained on native Linux Mint, except for those explicitly marked as WSL.


1. g++ -g -O0 slice_loop.cpp -o slice_loop ---- 2026-12-17 07:14:56 PM
2. Checksum: 3 , Duration [seconds]: 44.9892 ---- 2026-12-17 07:29:51 PM
3. g++ -g -O2 slice_loop.cpp -o slice_loop ---- 2026-12-17 07:30:39 PM 
4. Checksum: 3 , Duration [seconds]: 34.7532 ---- 2026-12-17 07:33:01 PM

## Median and Range statistics

1. g++ -g -O0 slice_loop.cpp -o slice_loop ---- 2026-12-20 12:18 am
2. for i in 1 2 3; do echo "--- Run $i ---"; ./slice_loop; done
Result:

--- Run 1 ---
Checksum: 3
Duration [seconds]: 34.8286
--- Run 2 ---
Checksum: 3
Duration [seconds]: 34.5644
--- Run 3 ---
Checksum: 3
Duration [seconds]: 34.6169

Sorted numbers : 34.5644, 34.6169, 34.8286
Median: 34.6169
Range(34.8286 - 34.5644): 0.2642

## -O0 vs -O2
1. g++ -g -O2 slice_loop.cpp -o slice_loop ---- 2026-12-20 12:41 am
2. sudo perf stat -e cycles,instructions ./slice_loop ---- 2026-12-20 12:42 am
Result:

Checksum: 3
Duration [seconds]: 26.4555

 Performance counter stats for './slice_loop':

   110.393.609.472      cycles                                                                
   148.290.715.324      instructions                                                          

      26,457695765 seconds time elapsed

      26,449820000 seconds user
       0,000999000 seconds sys

3. g++ -g -O0 slice_loop.cpp -o slice_loop ---- 2026-12-20 12:43 am
4. sudo perf stat -e cycles,instructions ./slice_loop ---- 2026-12-20 12:43 am
Result:

Checksum: 3
Duration [seconds]: 35.1456

 Performance counter stats for './slice_loop':

   143.578.392.035      cycles                                                                
   264.393.945.262      instructions                                                          

      35,147981564 seconds time elapsed

      35,139160000 seconds user
       0,000999000 seconds sys

----

## Counter Check on Linux Mint
### Check kernel/paranoid and run perf `stat` on Mint

1. uname -r && cat /proc/sys/kernel/perf_event_paranoid && perf stat -e cycles,instructions ./slice_loop ---- 2026-12-19 09:06 pm

### What each command in that line does

1. `uname -r`: prints the running kernel version, which matters when checking `perf` support and VM differences.
2. `cat /proc/sys/kernel/perf_event_paranoid`: prints the kernel's permission level for `perf` events (higher values restrict access more strictly).
3. `perf stat -e cycles,instructions ./slice_loop`: runs `./slice_loop`, asks the kernel to read two hardware counters (`cycles` and `instructions`), and prints totals at exit.

1.1. uname -r => 7.0.0-44-generic ---- 2026-12-19 09:27 pm
1.2. cat /proc/sys/kernel/perf_event_paranoid => 4 ---- 2026-12-19 09:28 pm
1.3. g++ -g -O2 slice_loop.cpp -o slice_loop ---- 2026-12-19 09:28 pm
1.4. perf stat -e cycles,instructions ./slice_loop ---- 2026-12-19 09:29 pm
Result of perf stat:
Error:
No supported events found.
Access to performance monitoring and observability operations is limited.
Consider adjusting /proc/sys/kernel/perf_event_paranoid setting to open
access to performance monitoring and observability operations for processes
without CAP_PERFMON, CAP_SYS_PTRACE or CAP_SYS_ADMIN Linux capability.
More information can be found at 'Perf events and tool security' document:
https://www.kernel.org/doc/html/latest/admin-guide/perf-security.html
perf_event_paranoid setting is 4:
  -1: Allow use of (almost) all events by all users
      Ignore mlock limit after perf_event_mlock_kb without CAP_IPC_LOCK
>= 0: Disallow raw and ftrace function tracepoint access
>= 1: Disallow CPU event access
>= 2: Disallow kernel profiling
To make the adjusted perf_event_paranoid setting permanent preserve it
in /etc/sysctl.conf (e.g. kernel.perf_event_paranoid = <setting>)

------

Solve privilege problem using `sudo` comment.

2. sudo perf stat -e cycles,instructions ./slice_loop ---- 2026-12-19 09:47 pm
Result: ---- 2026-12-19 09:48 pm

Checksum: 3
Duration [seconds]: 26.5797

 Performance counter stats for './slice_loop':

   110.415.892.715      cycles                                                                
   148.290.640.240      instructions                                                          

      26,582278994 seconds time elapsed

      26,553153000 seconds user
       0,024996000 seconds sys

-----

### Test software fallback 

3. sudo perf stat -e task-clock ./slice_loop ---- 2026-12-19 09:51 pm
Result:

Checksum: 3
Duration [seconds]: 26.4229

 Performance counter stats for './slice_loop':

         26.420,55 msec task-clock                                                            

      26,425288285 seconds time elapsed

      26,419827000 seconds user
       0,001999000 seconds sys

-----

4. sudo perf record -e cpu-clock -- ./slice_loop ---- 2026-12-19 09:54 pm
Result:

Checksum: 3
Duration [seconds]: 26.5204
[ perf record: Woken up 16 times to write data ]
[ perf record: Captured and wrote 4,072 MB perf.data (106071 samples) ]

Also `perf.data` file is created.

-----

5. sudo perf report -i perf.data --stdio | head -n 40 ---- 2026-12-19 09:57 pm
Result:

# To display the perf.data header info, please use --header/--header-only options.
#
#
# Total Lost Samples: 0
#
# Samples: 106K of event 'cpu-clock'
# Event count (approx.): 26517750000
#
# Overhead  Command     Shared Object         Symbol                                        
# ........  ..........  ....................  ..............................................
#
    54.55%  slice_loop  slice_loop            [.] main
    45.45%  slice_loop  slice_loop            [.] thread_work(unsigned long, unsigned long&)
     0.00%  slice_loop  [kernel.kallsyms]     [k] _raw_spin_unlock_irq
     0.00%  slice_loop  ld-linux-x86-64.so.2  [.] do_lookup_x
     0.00%  slice_loop  [kernel.kallsyms]     [k] _raw_spin_lock
     0.00%  slice_loop  [kernel.kallsyms]     [k] _raw_spin_unlock_irqrestore
     0.00%  slice_loop  [kernel.kallsyms]     [k] kernel_init_pages
     0.00%  slice_loop  ld-linux-x86-64.so.2  [.] _dl_relocate_object

-----

## Counter Check on WSL2

1. sudo perf stat -e cycles,instructions ./slice_loop ---- 2026-12-19 10:34:49 PM
WARNING: perf not found for kernel 6.18.58.1-microsoft
2. Resolve the problem. 
System has linux tools. Symbolic link created.
ls -la /usr/lib/linux-tools/ -> 6.8.0-155-generic
sudo ln -s /usr/lib/linux-tools/6.8.0-155-generic/perf /usr/local/bin/perf
3. sudo perf stat -e cycles,instructions ./slice_loop ---- 2026-12-19 11:00:35 PM
Result:

Checksum: 3
Duration [seconds]: 31.9192

 Performance counter stats for './slice_loop':

      110391861060      cycles
      148073157689      instructions                     #    1.34  insn per cycle

      31.921231056 seconds time elapsed

      34.696892000 seconds user
       0.000000000 seconds sys

----

## strace

`strace` intercepts and logs every system call (syscall) your program asks the Linux kernel to perform—this gives you the process → syscall → kernel map for Week 2.
** Hypothesis how many syscalls:** I guess very few syscalls, because there is not much I/O, so it probably makes almost no syscalls (I forgot a lot of this). 

1. strace -c ./slice_loop ---- 2026-12-19 11:19 pm
Result:

Checksum: 3
Duration [seconds]: 26.472
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 52,12    0,001006         503         2           futex
 19,02    0,000367         367         1           execve
 13,58    0,000262          11        23           mmap
  3,37    0,000065           9         7           mprotect
  2,64    0,000051          10         5           openat
  1,61    0,000031           5         6           fstat
  1,45    0,000028           5         5           close
  1,40    0,000027           6         4           read
  0,98    0,000019           6         3           brk
  0,88    0,000017          17         1           munmap
  0,57    0,000011           5         2           pread64
  0,57    0,000011          11         1           prlimit64
  0,47    0,000009           9         1         1 access
  0,31    0,000006           6         1           getrandom
  0,26    0,000005           5         1           arch_prctl
  0,26    0,000005           5         1           set_tid_address
  0,26    0,000005           5         1           set_robust_list
  0,26    0,000005           5         1           rseq
  0,00    0,000000           0         2           write
  0,00    0,000000           0         1           rt_sigaction
  0,00    0,000000           0         3           rt_sigprocmask
  0,00    0,000000           0         1           clone3
------ ----------- ----------- --------- --------- ----------------
100,00    0,001930          26        73         1 total

----

Hypothesis commentary with Gemini: 
Confirming your `strace -c` output shows almost zero kernel work (73 calls, ~1.93 ms total vs. 26.472 s runtime), validating your hypothesis.

1. **Read the scale:** 73 syscalls and ~0.0019 s inside the kernel out of 26.472 s wall time (~0.007%) is tiny—almost all time is spent in user-space math, not OS calls.
2. **Read the top lines:** `futex` is 52.12% of syscall time (2 calls, thread wait/join), and `execve` + `mmap` + `openat` + `clone3` are startup/loader/thread-spawn overhead.
3. **Why your logic was right:** The CPU only asks the OS kernel for help (a syscall) when it needs a protected resource like disk files, network, memory pages, or creating/waiting on threads. New info required: thread creation also create syscall which makes so much sense.
4. **How `slice_loop` behaved:** Aside from startup (`execve`, `mmap`, `openat`) and spawning/joining the thread (`clone3`, `futex`), your loop (`x = (x * 3) % 7`) only touches CPU registers—pure user-space math, so the kernel stayed idle for ~99.99% of the run.

# Valgrind Memcheck on slice_loop

**Hypothesis - Memory leak:** slice_loop.cpp should not have any memory leak. ---- 2026-12-19 11:35 pm
1. valgrind --leak-check=summary ./slice_loop ---- 2026-12-19 11:35 pm
Result:

==14252== Memcheck, a memory error detector
==14252== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==14252== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==14252== Command: ./slice_loop
==14252== 
Checksum: 3
Duration [seconds]: 66.5047
==14252== 
==14252== HEAP SUMMARY:
==14252==     in use at exit: 0 bytes in 0 blocks
==14252==   total heap usage: 4 allocs, 4 frees, 75,088 bytes allocated
==14252== 
==14252== All heap blocks were freed -- no leaks are possible
==14252== 
==14252== For lists of detected and suppressed errors, rerun with: -s
==14252== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)

-----

**Worth of note:** Valgrind took 66.507 seconds to complete, compared to approximately 25 seconds for a normal run. This result confirms the expectation that "Valgrind runs your unmodified binary on a simulated CPU and checks every memory access, making it significantly slower."
