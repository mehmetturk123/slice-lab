# Week 2 - Slice Loop Report

1. g++ -g -O0 slice_loop.cpp -o slice_loop ---- 2026-12-17 07:14:56 PM
2. Checksum: 3 , Duration [seconds]: 44.9892 ---- 2026-12-17 07:29:51 PM
3. g++ -g -O2 slice_loop.cpp -o slice_loop ---- 2026-12-17 07:30:39 PM 
4. Checksum: 3 , Duration [seconds]: 34.7532 ---- 2026-12-17 07:33:01 PM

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
Report of perf stat:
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
Report: ---- 2026-12-19 09:48 pm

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
Report:

Checksum: 3
Duration [seconds]: 26.4229

 Performance counter stats for './slice_loop':

         26.420,55 msec task-clock                                                            

      26,425288285 seconds time elapsed

      26,419827000 seconds user
       0,001999000 seconds sys

-----

4. sudo perf record -e cpu-clock -- ./slice_loop ---- 2026-12-19 09:54 pm
Report:

Checksum: 3
Duration [seconds]: 26.5204
[ perf record: Woken up 16 times to write data ]
[ perf record: Captured and wrote 4,072 MB perf.data (106071 samples) ]

Also `perf.data` file is created.

-----

5. sudo perf report -i perf.data --stdio | head -n 40 ---- 2026-12-19 09:57 pm
Report:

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
Report:

Checksum: 3
Duration [seconds]: 31.9192

 Performance counter stats for './slice_loop':

      110391861060      cycles
      148073157689      instructions                     #    1.34  insn per cycle

      31.921231056 seconds time elapsed

      34.696892000 seconds user
       0.000000000 seconds sys

----

