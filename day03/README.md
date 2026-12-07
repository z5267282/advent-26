# Day 03

## Part 1

- Idea: for each hash, find the next one in its row and complete the square
- DS: linear traversal of all hashes
- DS: being able to find next one in constant time
- DS: be able to check whether `(r,c)` has a hash

## Part 2

### Debugging Overcounting

```txt
$ ./a.out < part2-inputs/onesquare1.txt
case2 with p1, p2 0,0 0,4
  considered 4,0 4,4 as a point
case1 with p1, p2 0,4 4,0
case3 with p1, p2 0,4 4,4
  considered 0,4 0,4 as a point
case2 with p1, p2 4,0 4,4
2
$ cat part2-inputs/onesquare1.txt
#...#
.....
.....
.....
#...#
$ sed -n 55,70p part2.cpp
            // tr is top-left
            if (x2 < x1) {
                std::cout << "case1 with p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                consider_square(y1+dx, x1+dy, y2+dx, x2+dy);
            }
            // tr is top-right
            else if (x2 > x1) {
                std::cout << "case2 with p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                consider_square(y1+dx, x1-dy, y2+dx, x2-dy);
            }
            // same row: standard square algorithm
            else {
                std::cout << "case3 with p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                auto gap = dx, row = y1;
                consider_square(row+gap, x1, row+gap, x2);
            }
```

The conditions are wrong: need to check if same row first and then check for rhombus.
