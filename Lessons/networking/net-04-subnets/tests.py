from check import test, check_equal, run
from student import ip_to_int, int_to_ip, in_subnet, longest_prefix_match

ROUTES = {"10.0.0.0/8": "A", "10.1.0.0/16": "B", "10.1.2.0/24": "C", "0.0.0.0/0": "D"}


@test
def ip_to_number():
    check_equal(3232235521, ip_to_int("192.168.0.1"))


@test
def number_to_ip():
    check_equal("10.1.2.255", int_to_ip(167838463))


@test
def round_trip():
    check_equal("255.0.128.7", int_to_ip(ip_to_int("255.0.128.7")))


@test
def inside_subnet():
    check_equal(True, in_subnet("10.1.200.3", "10.1.0.0/16"))


@test
def outside_subnet():
    check_equal(False, in_subnet("10.2.0.1", "10.1.0.0/16"))


@test
def odd_prefix():
    check_equal(True, in_subnet("192.168.1.130", "192.168.1.128/26"))
    check_equal(False, in_subnet("192.168.1.127", "192.168.1.128/26"))


@test
def prefix_32_is_one_address():
    check_equal(True, in_subnet("8.8.8.8", "8.8.8.8/32"))
    check_equal(False, in_subnet("8.8.8.9", "8.8.8.8/32"))


@test
def prefix_0_is_everything():
    check_equal(True, in_subnet("1.2.3.4", "0.0.0.0/0"))


@test
def most_specific_wins():
    check_equal("C", longest_prefix_match(ROUTES, "10.1.2.7"))
    check_equal("B", longest_prefix_match(ROUTES, "10.1.9.9"))
    check_equal("A", longest_prefix_match(ROUTES, "10.200.0.1"))


@test
def default_route():
    check_equal("D", longest_prefix_match(ROUTES, "8.8.8.8"))


@test
def no_route():
    check_equal(None, longest_prefix_match({"10.0.0.0/8": "A"}, "11.0.0.1"))


run()
