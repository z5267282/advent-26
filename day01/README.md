## Part 1

I was wondering what if the three most occuring all have the same freq? The 
answer can be sanity checked with this Shell script.

```sh
sort -n -r input.txt | uniq -c | sort -n -k1,1nr | head -6
```

These were the results.

```txt
   7 737
   6 206
   6 284
   5 111
   5 113
   5 114
```

Clearly, the answer should be `737*206*284` and we don't have to worry about 
the edge case above.
