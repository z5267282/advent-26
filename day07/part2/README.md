# AoC 7.2

- `X` does not appear as the subject of any instruction
- i.e. there is no `X is ...` instruction
- that makes it harder to solve since we can't use our approach from part 1

## Shape

- the general shape of the solution will be the same
- try to find all points
  - l0=start with known locations
  - l1=process all remaining instructions that can be solved from l0
  - l2=process all remaining instructions that can be solved from l1
  - etc.

## Results

- the original part 1 solution with brute force was able to find 237 points
- taken from [here](./part1_all_points.cpp)

```sh
g++ part1_all_points.cpp -std=c++20
./a.out --debug < input.txt \
  | sed -n '/^state created/,/^#points/p' \
  | sed \$d
```

```txt
state created with
  - #dots=237
  - #spots=237
```

- the new part 2 solution is able to find 391
- so it is an improvement

```sh
python3 part2.py --debug X | grep -F '#points found='
```

```txt
#points found=391
```
