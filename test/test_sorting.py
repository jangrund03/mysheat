import unittest

from test.common import assert_sorted_operations


class SortingTests(unittest.TestCase):
    def test_small_cases_and_negative_values(self):
        cases = ([2, 1], [3, 1, 2], [5, -1, 0, -3, 2], [-5, -4, -3, -2, -1])
        for values in cases:
            with self.subTest(values=values):
                assert_sorted_operations(self, values)

    def test_algorithm_flags(self):
        values = [8, -4, 7, 0, 3, -9, 2, 1]
        for flag in ("--simple", "--medium", "--complex", "--adaptive"):
            with self.subTest(flag=flag):
                assert_sorted_operations(self, values, flag)

    def test_extreme_signed_values(self):
        values = [2147483647, -2147483648, 0, -1, 1]
        assert_sorted_operations(self, values)

    def test_space_separated_single_argument(self):
        assert_sorted_operations(self, [5, 1, -2, 4], one_argument=True)

    def test_single_number_emits_no_operations(self):
        assert_sorted_operations(self, [1])
