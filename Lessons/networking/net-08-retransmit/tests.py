from check import test, check_equal, run
from student import Sender


def sent(*segments):
    s = Sender()
    for seq, length in segments:
        s.send(seq, length)
    return s


@test
def in_flight_counts_bytes():
    check_equal(300, sent((1000, 100), (1100, 100), (1200, 100)).in_flight())


@test
def ack_removes_what_it_covers():
    s = sent((1000, 100), (1100, 100), (1200, 100))
    s.on_ack(1200)
    check_equal(100, s.in_flight())


@test
def ack_in_the_middle_of_a_segment():
    s = sent((1000, 100), (1100, 100))
    s.on_ack(1150)
    check_equal(100, s.in_flight())


@test
def third_duplicate_ack_retransmits():
    s = sent((1000, 100), (1100, 100), (1200, 100), (1300, 100), (1400, 100))
    check_equal(None, s.on_ack(1100))
    check_equal(None, s.on_ack(1100))
    check_equal(None, s.on_ack(1100))
    check_equal(1100, s.on_ack(1100))


@test
def only_once_per_loss():
    s = sent((1000, 100), (1100, 100), (1200, 100), (1300, 100), (1400, 100), (1500, 100))
    for _ in range(4):
        s.on_ack(1100)
    check_equal(None, s.on_ack(1100))


@test
def new_ack_starts_counting_again():
    s = sent((1000, 100), (1100, 100), (1200, 100), (1300, 100), (1400, 100))
    s.on_ack(1100)
    s.on_ack(1100)
    s.on_ack(1100)
    s.on_ack(1200)
    check_equal(None, s.on_ack(1200))
    check_equal(None, s.on_ack(1200))


@test
def timeout_retransmits_oldest():
    s = sent((1000, 100), (1100, 100))
    s.on_ack(1100)
    check_equal(1100, s.on_timeout())


@test
def timeout_doubles_rto():
    s = sent((1000, 100))
    s.on_timeout()
    s.on_timeout()
    s.on_timeout()
    check_equal(8.0, s.rto)


@test
def rto_has_a_limit():
    s = sent((1000, 100))
    for _ in range(10):
        s.on_timeout()
    check_equal(60.0, s.rto)


@test
def new_ack_resets_rto():
    s = sent((1000, 100), (1100, 100))
    s.on_timeout()
    s.on_ack(1100)
    check_equal(1.0, s.rto)


@test
def nothing_to_retransmit():
    s = sent((1000, 100))
    s.on_ack(1100)
    check_equal(None, s.on_timeout())


run()
