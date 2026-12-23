# Day 06

## Part 1

### Initial Idea

- work in rings
- remove outter rings until only 1 element is left
- it is given that the adjacencies will form a square grid
- the outter ring is any node with a degree of 2 (corner) or 3 (outter edge)

### Hesitation

- this is a famous algorithm but I'm forgetting how to do it in linear time
  - need a queue, but how can you efficiently know which next elements to enqueue?

## Part 2

### Annoying Bug

- The normalised Cartesian coordinates were not being made from the rotated grid

```txt
checking transpose
rotation of grid clockwise rotated 3 times
2 5 7
9 6 8
4 1 3
preparing Cartesian translation
1 : 0,1
2 : 2,2 # this is wrong, 2 is at (0,2)
3 : 0,0
4 : 0,2
5 : 2,1
6 : 1,1
7 : 2,0
8 : 1,0
9 : 1,2
src=1@11,20
dst=2@10,22
dx,dy=1,-2
cox+dx,coy+dy=3,0
```

```txt
auto check_grid(...
    auto rotated = rotate_grid(...
    if (DEBUG) ...
    auto const cartesian = map_grid_to_cartesian(grid, side_length);
    //                                           ^ Cartesian coordinates not based on rotated grid
```

### Benchmark

```txt
$ time ./a.out < input.txt
target=2026
anchor 1@47,30
anchor 2@29,59
anchor 3@56,35
target=2026 at location=35,51
./a.out < input.txt  0.06s user 0.00s system 95% cpu 0.063 total
```
