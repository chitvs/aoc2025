# Advent of Code 2025

My solutions for the [Advent of Code 2025](https://adventofcode.com/2025) challenges, written in C++.

## Repository structure

```text
.
└── src
    ├── 01/
    ├── 02/
    ├── ...
    └── 12/
        ├── input.txt
        ├── Makefile
        └── solution.cpp
````

## How to compile and run

Clone the repository:
```sh
git clone https://github.com/chitvs/aoc2025.git
cd aoc2025
```
Each day is self-contained. To compile and run a solution, navigate to the specific day's directory and use `make`.

```sh
cd src/<day>
make
./solution < input.txt
```

or

```sh
cd src/<day>
make run
```

## License

This repository is licensed under the MIT License.
