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

### Manual Analysis

- you can dump all points found and plot them to sanity check that there is a cross

```sh
./a.out --debug < input.txt \
    | sed -n '/POINTS START/,/POINTS END/p' \
    | sed -e 1d -e \$d
```

### Misinterpretation

- after plotting the points I realised that the cross doesn't have to be made of rings
- it could be four points that simply make a cross but they don't have to be in rings of one away
- they could also be slanted

### Grid

- to see the grid flat-mapped (i.e. only with rows and cols that exist) run this
  command

```sh
./a.out --debug < input.txt \
    | sed -n '/GRID START/,/GRID END/p' \
    | sed -e 1d -e \$d
```

- there is no row which shares 2 coordinates with any other row

```txt
$ ./a.out --debug < input.txt \
    | sed -n '/GRID START/,/GRID END/p' \
    | sed -e 1d -e \$d \
    | grep -E ',.*,'
10807:11262,12115,
10974:11719,12410,
11002:11189,11563,
11031:11517,12260,
11050:11305,11670,
11097:11176,12267,
11154:11413,11890,
11225:11368,12260,
11288:11216,11267,
11622:11454,11516,
18339:11579,11673,
18421:11716,12149,
```

### Sanity

- yes there is actually an instruction for where `X` is

```sh
$ python3 analyse.py
['HF is between WQGKGN and X\n']
```

- perhaps it's possible to find where `HF` and `WQGKGN` are
