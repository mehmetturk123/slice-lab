# Week 01: Slice 1 (slice-lab)

Dates: Thu 10 Dec to Fri 18 Dec 2026 (retro on the last day)
Plan time box: 1 h. This is a draft, not a contract.

## Goal (one sentence, shippable)
A `slice-lab` repo where one ~60-line C++ program builds with CMake, and I have found its planted out-of-bounds bug with ASan and stepped through it in GDB.

## Requirements (what must be true when done)
Write 3-5. Ask: could a stranger check each one with yes or no?
- Create clean repo with README document which explains planted out-of-bounds bug, command and outputs.  
- The bug must be reproducible/deterministic -> Every run produce same error. 
- ASan report gives you what type of error, what action produce error and where it occurs
- GDB session produces a backtrace that points at the same line.

## Components and how they interact (3-6 boxes)
Toolchain map: shell, CMake, compiler, ASan, GDB 

you ──► shell ──► cmake ──► (build files) ──► g++ ──► a.out
                                                   │
                                          run under ──► ASan report
                                                   │
                                                   └──► GDB trace

## Acceptance tests (written before the code)
Format: command I run -> what I expect to see.
Cover at least: clean build, normal run, ASan run, GDB session.

### Part A -- raw g++
1. g++ -g -O0 slice.cpp -o slice -> exit 0, ./slice exists
2. ./slice -> record exit code and printed output; compare with prediction (silently wrong, no crash)
3. g++ -g -O0 -fsanitize=address -fno-omit-frame-pointer slice.cpp -o slice_asan -> exit 0
4. ./slice_asan -> ERROR: AddressSanitizer: stack-buffer-overflow, with function, file:line, shadow-memory dump
5. gdb ./slice -> bt shows the frame and the file:line

### Part B -- CMake
1. cmake -B build && cmake --build build -> build/slice exists
2. cmake -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address -fno-omit-frame-pointer" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address" && cmake --build build-asan -> build-asan/slice exists
3. Compare: ./build/slice output == ./slice output; ./build-asan/slice error == ./slice_asan error
4. Open build/CMakeFiles/slice.dir/flags.make and confirm the flags match what you typed by hand in Part A

## What I can already do
- I can write C++ but have never used CMakeList, ASan, GDB. 

## Predicted roadblocks -> where I will pull from
- Reading an ASan report -> the report itself, top-down, before any doc
- What CMake actually does -> the generated build files (read them once)
- How to get a backtrace and read the frame?
- stack vs heap -> CS:APP Ch 1 skim (already on the card

## Unpredicted roadblocks -> found on the way
- GDB vs plain-run observation mismatch -- debugging changes the bug. 
  Root cause: GDB disables address randomization by default therefore every run produces same result.

## Planted bug / failure experiment for this week
Out-of-bounds access.
Prediction before running: what will happen WITHOUT ASan, and what will the ASan report name?
- Without ASan: It compiles, runs with incorrect values. Undefined Behaviour.
- With ASan: ASan  gives ERROR:stack-buffer-overflow. It creates detailed report. It shows what kind of error occured, what type of action happened and where the action done. 

## Reading (only when blocked)
CS:APP Ch 1, skim.

## Friday retro
1. Where did I struggle productively, and what did I learn?
2. Where did I waste time that a hint could have removed?
3. Where did I let AI or a video skip learning I should have done myself?
4. Which concept do I re-test next week?
5. Anything off-path for parking-lot.md?
Focus: did I read the ASan report fully before asking for help?

## Re-test (next week, blank file)
Plant a use-after-free and find it with no help.

## Design (before code)
**Main Purpose:** Sum all integer values inside array. 
1. **The array:** what type, what size, what does it store, what is its job in the program's story? -> Integer type, size of 5, it stores integer type of numbers and their jobs is to store numbersthat will be summed up. 
2. **The bad index:** how far past the end — +1, or much further? Which single line will ASan name-> Pass +1.
3. **The functions:** which function owns the array (`main` or a helper)? Which function performs the bad access — the same one, or a second one called from the first? You need at least two functions total. -> The main function owns the array and other summer function sums all values inside numbers and it performs the bad access. Array will given with pointer and count argument - old C style.
4. **The print:** what is printed, from where, in what format? One line, one value, or a loop? -> The sum of all values will be printed after summer function inside main function with one line and one value(sum).
5. **Your Friday-comparison value:** what do you expect that line to show on the first plain run? A number, garbage, nothing, a crash? -> Plain run: prints sum = (sum of your 5 fill values) + <garbage int>, exit 0. If you fill 1..5, that is 15 + garbage. If it crashes, my prediction is wrong.

## Lesson: a passing test does not mean the code is correct
Date: 2026-12-10

- What I saw: with `i < 6`, if the 6th spot holds 0, the test pass.
- Why this is dangerous: Still code is wrong, still we have Undefined Behaviour but we cannot dedicate from test
- Why ASan still catches it: It checks **where you read**, not **what value you got** 
