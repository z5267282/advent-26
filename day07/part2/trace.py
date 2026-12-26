'''attempt to trace the dependencies of X'''


from collections import deque
import re


def main():
    with open('input.txt') as f:
        ins = parse([l.strip() for l in f.readlines()])

    seen = set()
    q = deque()
    q.append('X')
    while q:
        curr = q.popleft() 
        if curr in seen:
            continue
        print(f'queue curr={curr}')

        seen.add(curr)

        done = False
        for i in ins:
            if i.keys[0] == curr:
                print(f'given ins {i} for curr={curr}')
                done = True
                break
        
        if not done:
            for i in ins:
                if curr in i.keys:
                    print(f'partial {i} for curr={curr}')
                    for dep in i.keys:
                        q.append(dep)


class Instruction:
    def __init__(self, keys: list[int], label: str):
        self.keys = keys
        self.label = label


    def __str__(self) -> str:
        return f'{self.label} with {self.keys}'


def parse(lines: list[str]) -> list[Instruction]:
    ans = []
    for line in lines:
        if ' is at ' in line:
            keys = [line.split(' is at ')[0]]
            ans.append(Instruction(keys, 'known'))
        elif ' is between ' in line:
            src, rhs = line.split(' is between ', maxsplit=1)
            a, b = rhs.split(' and ')
            keys = [src, a, b]
            ans.append(Instruction(keys, 'between'))
        else:
            data = re.search(r'^(.*) is .*from (.*)', line)
            keys = [data.group(1), data.group(2)]
            ans.append(Instruction(keys, 'from'))

    return ans


if __name__ == '__main__':
    main()
