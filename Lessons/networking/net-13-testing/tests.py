from check import test, check_equal, check_true, run
from student import test_cases

M = 0xFFFFFFFF


def lt(a, b):
    return ((a - b) & M) >= 0x80000000


def make(keep_early=True, plain_compare=False, count_duplicates=False, take_overlap=True, chain=True):
    """A receiver like the one in lesson 7, with one bug switched on by the arguments."""
    before = (lambda a, b: a < b) if plain_compare else lt

    def ack(isn, segments):
        nxt, saved = isn, []

        def take(seq, length):
            nonlocal nxt
            end = (seq + length) & M
            if count_duplicates and seq == (nxt - length) & M:
                nxt = (nxt + length) & M
                return True
            if before(nxt, seq) or not before(nxt, end):
                return False
            if not take_overlap and seq != nxt:
                return False
            nxt = end
            return True

        for seq, length in segments:
            if length == 0:
                continue
            if take(seq, length):
                moved = True
                while moved:
                    moved = False
                    for item in list(saved):
                        if take(*item) or not before(nxt, (item[0] + item[1]) & M):
                            saved.remove(item)
                            moved = chain
                            if not chain:
                                break
            elif keep_early and before(nxt, seq):
                saved.append((seq, length))
        return nxt

    return ack


correct = make()
BROKEN = {
    "drops_early_segments": make(keep_early=False),
    "plain_compare": make(plain_compare=True),
    "counts_duplicates": make(count_duplicates=True),
    "ignores_overlap": make(take_overlap=False),
    "chains_only_one": make(chain=False),
}


def caught(receiver):
    return any(receiver(isn, segs) != expected for isn, segs, expected in test_cases())


@test
def cases_are_well_formed():
    cases = test_cases()
    check_true(isinstance(cases, list) and len(cases) > 0, "test_cases should return a non-empty list")
    for case in cases:
        check_true(isinstance(case, tuple) and len(case) == 3, f"each case is (isn, segments, expected_ack): {case!r}")


@test
def every_expected_ack_is_right():
    for isn, segs, expected in test_cases():
        check_equal(correct(isn, segs), expected)


@test
def catches_dropped_early_segments():
    check_true(caught(BROKEN["drops_early_segments"]), "no case caught the receiver that drops early segments:")


@test
def catches_plain_compare():
    check_true(caught(BROKEN["plain_compare"]), "no case caught the receiver that compares with <:")


@test
def catches_counted_duplicates():
    check_true(caught(BROKEN["counts_duplicates"]), "no case caught the receiver that counts duplicates:")


@test
def catches_ignored_overlap():
    check_true(caught(BROKEN["ignores_overlap"]), "no case caught the receiver that ignores overlap:")


@test
def catches_single_chain():
    check_true(caught(BROKEN["chains_only_one"]), "no case caught the receiver that joins only one saved segment:")


run()
