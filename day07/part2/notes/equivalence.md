# Equivalence

- some instructions are equivalent

```txt
grep -E -x '(WQGKGN|FVQPG) is between BNBVKK and N' input.txt
WQGKGN is between BNBVKK and N
FVQPG is between BNBVKK and N
```

- `WQGKGN` and `FVQPG` are at the same spot
- finding one will help us find the other
- some simple data processing will help us find all equivalences
