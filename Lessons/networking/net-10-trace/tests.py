from check import test, check_equal, run
from student import parse, retransmissions, dup_acks, first_reset

A, B = "10.0.0.1.5000", "10.0.0.2.80"


def data(t, src, dst, start, n, ack=7001):
    return f"{t:.6f} IP {src} > {dst}: Flags [P.], seq {start}:{start + n}, ack {ack}, length {n}"


def pure_ack(t, src, dst, ack):
    return f"{t:.6f} IP {src} > {dst}: Flags [.], ack {ack}, length 0"


HANDSHAKE = [
    f"0.000100 IP {A} > {B}: Flags [S], seq 1000, length 0",
    f"0.000250 IP {B} > {A}: Flags [S.], seq 7000, ack 1001, length 0",
    pure_ack(0.0003, A, B, 7001),
]

# 1101 is lost: the receiver keeps asking for it, then it is sent again
LOSS = HANDSHAKE + [
    data(0.001, A, B, 1001, 100), pure_ack(0.0011, B, A, 1101),
    data(0.0012, A, B, 1101, 100),
    data(0.0013, A, B, 1201, 100), pure_ack(0.0014, B, A, 1101),
    data(0.0015, A, B, 1301, 100), pure_ack(0.0016, B, A, 1101),
    data(0.0017, A, B, 1401, 100), pure_ack(0.0018, B, A, 1101),
    data(0.0019, A, B, 1101, 100), pure_ack(0.0021, B, A, 1501),
]


@test
def parse_data_segment():
    p = parse(data(0.001, A, B, 1001, 100))
    check_equal(0.001, p["time"])
    check_equal(A, p["src"])
    check_equal(B, p["dst"])
    check_equal("P.", p["flags"])
    check_equal(1001, p["seq"])
    check_equal(7001, p["ack"])
    check_equal(100, p["length"])


@test
def parse_pure_ack():
    p = parse(pure_ack(0.0003, A, B, 7001))
    check_equal(".", p["flags"])
    check_equal(None, p["seq"])
    check_equal(7001, p["ack"])
    check_equal(0, p["length"])


@test
def parse_syn():
    p = parse(HANDSHAKE[0])
    check_equal("S", p["flags"])
    check_equal(1000, p["seq"])
    check_equal(None, p["ack"])


@test
def no_retransmissions_in_a_clean_trace():
    check_equal([], retransmissions(HANDSHAKE + [data(0.001, A, B, 1001, 100), data(0.002, A, B, 1101, 100)]))


@test
def finds_the_retransmission():
    check_equal([1101], retransmissions(LOSS))


@test
def same_seq_from_the_other_side_is_not_a_retransmission():
    check_equal([], retransmissions(HANDSHAKE + [data(0.001, A, B, 1001, 100), data(0.002, B, A, 1001, 100)]))


@test
def counts_dup_acks():
    check_equal(3, dup_acks(LOSS))


@test
def acks_from_two_sides_are_not_duplicates():
    check_equal(0, dup_acks([pure_ack(0.1, A, B, 500), pure_ack(0.2, B, A, 500)]))


@test
def finds_the_reset():
    trace = LOSS + [f"0.005000 IP {B} > {A}: Flags [R.], seq 7001, ack 1501, length 0"]
    check_equal(0.005, first_reset(trace))


@test
def no_reset():
    check_equal(None, first_reset(LOSS))


run()
