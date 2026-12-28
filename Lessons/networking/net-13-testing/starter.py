# Each case is (isn, segments, expected_ack).
# segments is a list of (seq, length) in the order they arrive.
def test_cases():
    return [
        (1000, [(1000, 100), (1100, 100)], 1200),  # two segments in order
        # TODO: add cases that break each of the five broken receivers
    ]
