import random
import unittest

from test.common import assert_sorted_operations


class LargerInputTests(unittest.TestCase):
    def test_deterministic_random_permutations(self):
        rng = random.Random(20261129)
        for size in (100, 500):
            values = list(range(-size // 2, size - size // 2))
            rng.shuffle(values)
            with self.subTest(size=size):
                assert_sorted_operations(self, values, timeout=30)
