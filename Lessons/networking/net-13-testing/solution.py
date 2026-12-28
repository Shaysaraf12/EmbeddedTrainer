# Each case is (isn, segments, expected_ack).
# segments is a list of (seq, length) in the order they arrive.
def test_cases():
    return [
        (1000, [(1000, 100), (1100, 100)], 1200),                    # two segments in order
        (1000, [(1100, 100), (1000, 100)], 1200),                    # reordered: the early one must be kept
        (0xFFFFFF00, [(0xFFFFFF00, 256), (0, 100)], 100),            # the sequence number wraps to 0
        (1000, [(1000, 100), (1000, 100), (1100, 100)], 1200),       # a duplicate must not count twice
        (1000, [(1000, 100), (1050, 100)], 1150),                    # overlap: take only the new part
        (1000, [(1200, 100), (1100, 100), (1000, 100)], 1300),       # one gap fills, two saved ones follow
    ]
