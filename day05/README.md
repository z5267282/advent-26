# Day 05

## Part 1

- for convenience there is a debugging flag

```sh
./a.out --debug < input.txt
```

- shape is clearly a backtracking problem
- 9 tokens: 9-exponential tree
- layer 1: `9`
- layer 2: `9*9`
- layer 3: `9*9*9`
- so about a `9^3` or `O(n^3)`

- need to support integer operations
- string-replace can be done on demand
- octal? I need to revise
  - just use `std::oct` from `<ios>`
  - alternative is a base-conversion algorithm

### Parsing Issues

- it's a bit annoying to parse a space-delimited line with `operator<<()`
- need to run `std::getline` to get the entire line in first, and then tokenise with `operator<<()`

## Part 2

- disregarding time analysis, it might be possible to just prune 
- i.e. don't backtrack if the answer grows to over 4 digits
  - didn't work, segfaulted
  - did work, was just previously infinitely recursing over seen branches
