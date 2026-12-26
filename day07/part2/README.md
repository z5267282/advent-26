# AoC 7.2

- `X` only appears indirectly in the instructions
- i.e. there is no `X is ...` instruction

```txt
$ python3 analyse.py X
HF is between WQGKGN and X
```

- we can try to work backwards from this
- i.e. try find `HF` and `WQGKGN`

## Equivelance

- some instructions are equivalent

```txt
$ grep -E -x '(WQGKGN|FVQPG) is between BNBVKK and N' input.txt
WQGKGN is between BNBVKK and N
FVQPG is between BNBVKK and N
```

- so `WQGKGN` and `FVQPG` are at the same spot

## Shape

- the general shape of the solution will be the same
- find all points
- some points must be found by re-arranging formulas

- `A is between B and X`

```txt

x(HF) = (x(B)+x(X))/2

2*x(HF) = x(B)+x(X)

x(X) = 2*x(HF)-x(B)
x(B) = 2*x(HF)-x(X)
```
