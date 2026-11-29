from concurrent.futures import ThreadPoolExecutor
from importlib import import_module
from io import StringIO
from pathlib import Path
import sys
import unittest

sys.dont_write_bytecode = True

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

MODULES = (
    "test.test_errors",
    "test.test_sorting",
    "test.test_large",
    "test.test_bench",
)


def run_module(module_name):
    module = import_module(module_name)
    suite = unittest.TestLoader().loadTestsFromModule(module)
    output = StringIO()
    result = unittest.TextTestRunner(stream=output, verbosity=2).run(suite)
    return module_name, output.getvalue(), result.wasSuccessful()


def main():
    with ThreadPoolExecutor(max_workers=len(MODULES)) as pool:
        results = list(pool.map(run_module, MODULES))
    for module_name, output, _ in results:
        print(f"=== {module_name} ===")
        print(output, end="")
    successes = sum(success for _, _, success in results)
    print(f"\n{successes}/{len(results)} test modules passed")
    return successes != len(results)


if __name__ == "__main__":
    raise SystemExit(main())
