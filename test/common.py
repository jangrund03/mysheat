import os
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(os.environ.get("PUSH_SWAP", ROOT / "push_swap"))


def run_push_swap(values, *flags, timeout=20):
    args = [str(BINARY), *flags, *(str(value) for value in values)]
    return subprocess.run(args, capture_output=True, text=True, timeout=timeout)


def assert_sorted_operations(testcase, values, *flags, timeout=20, one_argument=False):
    arguments = [" ".join(str(value) for value in values)] if one_argument else values
    result = run_push_swap(arguments, *flags, timeout=timeout)
    testcase.assertEqual(result.returncode, 0, result.stderr)
    testcase.assertEqual(result.stderr, "")
    assert_operation_stream(testcase, values, result.stdout)
    return len(result.stdout.splitlines())


def assert_operation_stream(testcase, values, output):
    a = list(values)
    b = []
    operations = output.splitlines()
    for operation in operations:
        if operation == "sa" and len(a) > 1:
            a[0], a[1] = a[1], a[0]
        elif operation == "sb" and len(b) > 1:
            b[0], b[1] = b[1], b[0]
        elif operation == "ss":
            if len(a) > 1:
                a[0], a[1] = a[1], a[0]
            if len(b) > 1:
                b[0], b[1] = b[1], b[0]
        elif operation == "pa" and b:
            a.insert(0, b.pop(0))
        elif operation == "pb" and a:
            b.insert(0, a.pop(0))
        elif operation in ("ra", "rb", "rr"):
            if operation in ("ra", "rr") and a:
                a.append(a.pop(0))
            if operation in ("rb", "rr") and b:
                b.append(b.pop(0))
        elif operation in ("rra", "rrb", "rrr"):
            if operation in ("rra", "rrr") and a:
                a.insert(0, a.pop())
            if operation in ("rrb", "rrr") and b:
                b.insert(0, b.pop())
        else:
            testcase.fail(f"unknown or invalid operation: {operation!r}")
    testcase.assertEqual(a, sorted(values))
    testcase.assertEqual(b, [])
    return len(operations)
