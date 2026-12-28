"""A tiny test runner for the Python lessons.

It prints results in the same format as Unity, the C test library, so the app reads
both the same way:  tests.py:LINE:name:PASS  or  tests.py:LINE:name:FAIL: message
"""
import inspect
import sys
import traceback

_tests = []


class Failure(Exception):
    pass


def test(fn):
    """Marks a function as a test."""
    _tests.append(fn)
    return fn


def check_equal(expected, actual):
    if expected == actual and type(expected) is type(actual):
        return
    if isinstance(expected, bool) or isinstance(actual, bool):
        raise Failure(f"Expected {expected} Was {actual}")
    if isinstance(expected, int) and isinstance(actual, int):
        raise Failure(f"Expected {expected} Was {actual}")
    if isinstance(expected, str) and isinstance(actual, str):
        raise Failure(f"Expected '{expected}' Was '{actual}'")
    raise Failure(f"Expected '{expected!r}' Was '{actual!r}'")


def check_true(value, message="Expected True"):
    if value is not True:
        raise Failure(f"{message} Was {value!r}")


def run():
    failures = 0
    for fn in _tests:
        line = inspect.getsourcelines(fn)[1]
        try:
            fn()
            print(f"tests.py:{line}:{fn.__name__}:PASS")
        except Failure as e:
            failures += 1
            print(f"tests.py:{line}:{fn.__name__}:FAIL: {e}")
        except Exception as e:  # an error inside the learner's code
            failures += 1
            frames = traceback.extract_tb(e.__traceback__)
            mine = [f for f in frames if f.filename.endswith("student.py")]
            where = f" (student.py, line {mine[-1].lineno})" if mine else ""
            print(f"tests.py:{line}:{fn.__name__}:FAIL: {type(e).__name__}: {e}{where}")
    print("\n-----------------------")
    print(f"{len(_tests)} Tests {failures} Failures 0 Ignored")
    print("OK" if not failures else "FAIL")
    sys.stdout.flush()
    sys.exit(1 if failures else 0)
