import unittest

from test.common import run_push_swap


class InputValidationTests(unittest.TestCase):
    def assert_error(self, values):
        result = run_push_swap(values)
        self.assertEqual(result.stdout, "")
        self.assertEqual(result.stderr, "Error\n")
        self.assertNotEqual(result.returncode, 0)

    def test_invalid_tokens_and_duplicates(self):
        for values in (["abc"], ["1x", "2"], ["+"], ["1", "01"], ["-3", "-03"]):
            with self.subTest(values=values):
                self.assert_error(values)

    def test_out_of_range_and_very_large_numbers(self):
        for value in ("2147483648", "-2147483649", "9" * 100, "-" + "9" * 100):
            with self.subTest(value=value):
                self.assert_error([value])

    def test_empty_single_argument(self):
        self.assert_error([""])

    def test_integer_boundaries_are_accepted(self):
        result = run_push_swap(["2147483647", "-2147483648"])
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stderr, "")
