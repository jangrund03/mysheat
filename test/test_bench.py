import re
import unittest
from collections import Counter

from test.common import assert_operation_stream, run_push_swap


OPERATIONS = ("sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr")


class BenchmarkTests(unittest.TestCase):
	def test_adaptive_benchmark_keeps_operations_on_stdout(self):
		values = [4, 67, 3, 87, 23]
		result = run_push_swap(values, "--bench", "--adaptive")
		self.assertEqual(result.returncode, 0, result.stderr)
		assert_operation_stream(self, values, result.stdout)
		lines = result.stderr.splitlines()
		self.assertEqual(len(lines), 5)
		self.assertEqual(lines[0], "[bench] disorder: 40.00%")
		self.assertEqual(lines[1], "[bench] strategy: Adaptive / O(n√n)")
		counts = Counter(result.stdout.splitlines())
		reported = {}
		for operation in OPERATIONS:
			match = re.search(rf"\b{operation}: (\d+)", result.stderr)
			self.assertIsNotNone(match, operation)
			reported[operation] = int(match.group(1))
			self.assertEqual(reported[operation], counts[operation], operation)
		total = re.search(r"\[bench\] total_ops: (\d+)", result.stderr)
		self.assertIsNotNone(total)
		self.assertEqual(int(total.group(1)), len(result.stdout.splitlines()))

	def test_bench_and_strategy_flags_can_be_in_either_order(self):
		cases = (
			([5, 4, 3, 2, 1], ("--bench", "--simple"), "Simple / O(n²)"),
			([-2147483643, -2147483648, -2147483645, -2147483647,
				-2147483644, -2147483646], ("--medium", "--bench"),
				"Medium / O(n√n)"),
			([5, 1, 4, 2, 3, 0], ("--bench", "--complex"), "Complex / O(n log n)"),
		)
		for values, flags, strategy in cases:
			with self.subTest(flags=flags):
				result = run_push_swap(values, *flags)
				self.assertEqual(result.returncode, 0, result.stderr)
				assert_operation_stream(self, values, result.stdout)
				self.assertIn(f"[bench] strategy: {strategy}\n", result.stderr)
