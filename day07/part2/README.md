# AoC 7.2

- `X` does not appear as the subject of any instruction
- i.e. there is no `X is ...` instruction
- that makes it harder to solve since we can't use our approach from part 1

## Final Conclusion

- the furthest i got was trying to graph out the dependency chain
- it is >2900 keys long

```sh
python3 part2.py | sed -n '/dfs from X/,$p' | wc -l
```

```txt
    2989
```

## Shape

- the general shape of the solution will be the same
- try to find all points
  - `l0`: start with known locations
  - `l1`: process all remaining instructions that can be solved from`l0`
  - `l2`: process all remaining instructions that can be solved from`l1`
  - ... continue

## Results

| solver          | #solutions |
| --------------- | ---------- |
| part 1 original | 237        |
| part 2 improved | 391        |

- the part 2 upgrade was able to find more keys
- however, there are still 910 keys in total so about two-thirds of them are
  unsolved
  - this includes the target `X`

```sh
python3 part2.py --debug X | grep -F '#keys found='
```

```txt
#keys found=910
```

### Recreate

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

- to run the part 2 improved solution

```sh
python3 part2.py --debug X | grep -F '#points found='
```

```txt
#points found=391
```
