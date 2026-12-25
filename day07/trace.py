'''attempt to trace the dependencies of X'''

from dataclasses import dataclass, field
import re


def main():
    with open('input.txt') as f:
        ins = parse(f.readlines())
        for i in ins:
            print(i)


@dataclass
class Instruction:
    keys: set[str] = field(default_factory=set)
    label: str


def parse(lines: list[str]) -> list[Instruction]:
    ans = []
    for line in lines:
        if ' is at ' in line:
            keys = set([line.split(' is at ')[0]])
            ans.append(Instruction(keys, 'known'))
        elif ' is between ' in line:
            src, rhs = line.split(' is between ', maxsplit=1)
            a, b = rhs.split(' and ')
            keys = set([src, a, b])
            ans.append(Instruction(keys, 'between'))
        else:
            data = re.search(r'^(.*) is .*from (.*)')
            keys = set([data.group(1), data.group(2)])
            ans.append(Instructions(keys, 'from'))

    return ans


if __name__ == '__main__':
    main()
