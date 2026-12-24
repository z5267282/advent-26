# Day 7

## Part 1

### Shape

- implement a solver strategy for each of the three instructions
- `virtual auto solve() -> (x,y)`
- recursively call solve on dependencies
- map `{ key: Instruction* }`

## Part 2

- it doesn't mean the key is `X`
- it means a geographic X I'm pretty sure

### Dependency Complications

- not all points are locatable for example `RJMCV`
- it was never located hence any point dependent on it cannot be located
  - `PCFFS`
  - `RMN`

```txt
$  grep -F RJMCV input.txt
PCCFS is between RJMCV and FHT
RMN is +62,+159 from RJMCV
```

- for now these points will need to be filtered as unlocatable
- so there are actually only 237 locatable keys despite being 626 keys

```txt
#locations=626
...
state created with
  - #dots=237
  - #spots=237
```

### Inefficiency

- it would be better to DFS the keys in order of dependencies
  - i.e. all the `KnownLocations`
  - then anything 1 away
  - then anything 2 away
