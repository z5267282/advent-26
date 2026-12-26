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
