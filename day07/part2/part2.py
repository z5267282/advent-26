from abc import ABC, abstractmethod
from dataclasses import dataclass, field


def main():
    with open('input.txt', 'r') as f:
        lines = [l.strip() for l in f.readlines()]

    points, info = parse_all(lines)
    unsolved = set([p for p in info if not p in points])
    prev = len(unsolved)+1
    # we keep looping whilst
    #   1. there are unsolved points
    #   2. the unsolved set decreases in size
    while unsolved and len(unsolved) < prev:
        for u in unsolved:
            locators, equivalences = info[u]
            if point := equivalent_point_found(points, equivalences):
                points[u] = point
                unsolved.remove(u)
                break

            for locator in locators:
                if point := locator.solve(points):
                    pass

        prev = len(unsolved)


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


type Locators = list[Locator]
# other keys which share an identical instruction
type Equivalences = set[Key]
type State = tuple[Locators, Equivalences]
# Anything that helps us locate a key
type KeyInfo = dict[Key, State]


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
    a: Point
    b: Point

    def solve(self, points: Points) -> Point | None:
        if self.a not in points or self.b not in points:
            return None

        xa, ya = points[self.a]
        xb, yb = points[self.b]
        return int(self.ca*xa + self.cb*xb), int(self.ca*ya + self.cb*yb)


def parse_all(lines: list[str]) -> tuple[Points, KeyInfo]:
    return {}, {}


def equivalent_point_found(points: Points,
                           equivalences: Equivalences) -> Point | None:
    for eq in equivalences:
        if eq in points:
            return points[eq]

    return None


if __name__ == '__main__':
    main()
