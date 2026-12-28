from check import test, check_equal, run
from student import Reno


def one_rtt(r):
    """An ACK arrives for every segment in the window."""
    for _ in range(r.cwnd):
        r.on_ack()


@test
def starts_at_1():
    check_equal(1, Reno().cwnd)


@test
def slow_start_doubles_every_rtt():
    r = Reno()
    for expected in (2, 4, 8, 16):
        one_rtt(r)
        check_equal(expected, r.cwnd)


@test
def stops_doubling_at_ssthresh():
    r = Reno(ssthresh=8)
    for _ in range(3):
        one_rtt(r)
    check_equal(8, r.cwnd)
    one_rtt(r)
    check_equal(9, r.cwnd)


@test
def avoidance_adds_1_per_rtt():
    r = Reno(ssthresh=4)
    r.cwnd = 10
    one_rtt(r)
    check_equal(11, r.cwnd)
    one_rtt(r)
    check_equal(12, r.cwnd)


@test
def avoidance_waits_for_a_full_window():
    r = Reno(ssthresh=4)
    r.cwnd = 10
    for _ in range(9):
        r.on_ack()
    check_equal(10, r.cwnd)


@test
def triple_dup_halves():
    r = Reno()
    r.cwnd = 20
    r.on_triple_dup_ack()
    check_equal(10, r.cwnd)
    check_equal(10, r.ssthresh)


@test
def timeout_back_to_1():
    r = Reno()
    r.cwnd = 20
    r.on_timeout()
    check_equal(1, r.cwnd)
    check_equal(10, r.ssthresh)


@test
def ssthresh_at_least_2():
    r = Reno()
    r.cwnd = 3
    r.on_timeout()
    check_equal(2, r.ssthresh)


@test
def slow_start_again_after_timeout():
    r = Reno()
    r.cwnd = 20
    r.on_timeout()
    one_rtt(r)
    one_rtt(r)
    check_equal(4, r.cwnd)


run()
