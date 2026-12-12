# Lab 6 - CPU Scheduling Policies

## Files
- `main.cpp`    reads the input, runs each requested policy, prints the result
- `io.cpp`      input parsing and trace / stats printing
- `scheduler.h` shared structs and function declarations
- `algorithms/fcfs.cpp`, `algorithms/rr.cpp`, `algorithms/spn.cpp`, `algorithms/srt.cpp`, `algorithms/hrrn.cpp`, `algorithms/fb1.cpp`, `algorithms/fb2i.cpp`, `algorithms/aging.cpp`
  one policy per file

## Compile
    make

## Run
    ./lab6 < testcases/01a-input.txt
    cat testcases/01a-input.txt | ./lab6

## Test
    ./lab6 < testcases/01a-input.txt

    ./lab6 < testcases/01a-input.txt | diff testcases/01a-output.txt -

    for f in testcases/*-input.txt; do
    ./lab6 < $f | diff -q ${f%-input.txt}-output.txt - > /dev/null && echo "PASS $f" || echo "FAIL $f"
    done

## Notes
- Policies: 1 FCFS, 2-q RR, 3 SPN, 4 SRT, 5 HRRN, 6 FB-1, 7 FB-2i, 8-q Aging.
- Aging has no service times, so it is only available in `trace` mode.
