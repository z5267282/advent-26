from abc import ABC, abstractmethod
import argparse
from collections import defaultdict
from dataclasses import dataclass, field
import re


def main():
    '''usage: python3 part2.py [--debug] <target>'''
    args = parse_args()

    with open('input.txt', 'r') as f:
        lines = [l.strip() for l in f.readlines()]

    points, info = parse_all(lines)
    unsolved = set([p for p in info if not p in points])
    while unsolved:
        rem = []
        for u in unsolved:
            if point := info[u].attempt(points):
                points[u] = point
                rem.append(u)

        for r in rem:
            unsolved.remove(r)

        if not rem:
            break

    if args.debug:
        print(f'#points found={len(points)}')
        for k in sorted(points):
            print(f'  - {k}={points[k]}')

        print(f'#keys found={len(info)}')
        for k in sorted(info):
            print(f'  - {k}')

    target = args.target
    if target in points:
        x, y = points[target]
        print(f'{target} is at {x},{y}')
    else:
        print('target not found')

    print(f'dfs from {args.target}')
    dfs(info, args.target)


# (x, y)
type Point = tuple[int, int]
type Key = str
type Points = dict[Key, Point]


class Locator(ABC):
    @abstractmethod
    def solve(self, points: Points) -> Point | None:
        pass

    # note subclasses will compare inequal if the types of self and other don't
    # match


@dataclass
class State:
    equivalences: set[Key] = field(default_factory=set)
    locators: list[Locator] = field(default_factory=list)

    def attempt(self, points: Points) -> Point | None:
        if point := self.equivalent_point(points):
            return point

        return self.located_point(points)

    def equivalent_point(self, points: Points) -> Point | None:
        for eq in self.equivalences:
            if eq in points:
                return points[eq]

        return None

    def located_point(self, points: Points) -> Point | None:
        for locator in self.locators:
            if point := locator.solve(points):
                return point

        return None


# Anything that helps us locate a key
type KeyInfo = defaultdict[Key, State]


@dataclass
class FromLocator(Locator):
    dx: int
    dy: int
    src: Key

    def solve(self, points: Points) -> Point | None:
        if self.src not in points:
            return None

        x, y = points[self.src]
        return self.dx+x, self.dy+y


@dataclass
class TwoPointLocator(Locator):
    '''A locator that solves from two Points.
    - X(src) = C(a)*X(a) + C(b)*X(b)
    - Y(src) = C(a)*Y(a) + C(b)*Y(b)'''

    ca: float
    cb: float
    a: Key
    b: Key

    def solve(self, points: Points) -> Point | None:
        if self.a not in points or self.b not in points:
            return None

        xa, ya = points[self.a]
        xb, yb = points[self.b]
        return int(self.ca*xa + self.cb*xb), int(self.ca*ya + self.cb*yb)


def parse_args():
    parser = argparse.ArgumentParser()
    parser.add_argument('target', type=str)
    parser.add_argument('--debug', action='store_true')

    return parser.parse_args()


def parse_all(lines: list[str]) -> tuple[Points, KeyInfo]:
    points: Points = {}
    info: KeyInfo = defaultdict(State)

    def parse_line(line: str):
        '''We either locate keys or create locators'''
        if ' is at ' in line:
            key, coords = line.split(' is at ', maxsplit=1)
            x, y = coords.split(',', maxsplit=1)
            points[key] = int(x), int(y)
        elif match := re.fullmatch(r'([^ ]+) is ([^,]+),([^ ]+) from ([^ ]+)',
                                   line):
            key = match.group(1)
            rdx, rdy = match.group(2), match.group(3)
            dx, dy = int(rdx), int(rdy)
            src = match.group(4)

            info[key].locators.append(FromLocator(dx, dy, src))
            info[src].locators.append(FromLocator(-1*dx, -1*dy, key))
        elif match := re.fullmatch(r'([^ ]+) is between ([^ ]+) and ([^ ]+)',
                                   line):
            mid, a, b = match.group(1), match.group(2), match.group(3)

            info[mid].locators.append(TwoPointLocator(0.5, 0.5, a, b))
            info[a].locators.append(TwoPointLocator(2.0, -1.0, mid, b))
            info[b].locators.append(TwoPointLocator(2.0, -1.0, mid, a))

    def find_equivalences():
        for key, inf in info.items():
            for locator in inf.locators:
                for eq, eqinf in info.items():
                    if eq == key:
                        continue

                    # add a two way edge eventually when we traverse eq as key
                    if any(locator == i for i in eqinf.locators):
                        inf.equivalences.add(eq)

    for line in lines:
        parse_line(line)
    find_equivalences()

    return points, info


def dfs(info: KeyInfo, src: Key):
    '''Try to trace the full path of dependencies needed to calculate a 
    target'''
    seen, locators = set(), []

    def _dfs(root: Key, depth: int):
        if root in seen:
            return

        def depth_print(msg: str):
            print('  '*depth, msg, sep='')

        depth_print(root)

        for locator in info[root].locators:
            if locator in locators:
                continue

            locators.append(locator)

            depth_print(f'- {locator}')
            if isinstance(locator, FromLocator):
                _dfs(locator.src, depth+1)
            elif isinstance(locator, TwoPointLocator):
                _dfs(locator.a, depth+1)
                _dfs(locator.b, depth+1)

        seen.add(root)

    _dfs(src, 0)


if __name__ == '__main__':
    main()
