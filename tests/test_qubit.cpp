#include "Qubit.h"
#include "test.h"

#include <iostream>
#include <sstream>

// |+> = H|0> = (1, 1)/sqrt(2) and |-> = H|1> = (1, -1)/sqrt(2).

TEST(z_turns_plus_into_minus)
{
	Qubit q(0);
	q.H()->Z();
	Qubit minus(1);
	minus.H();
	CHECK(q == minus);
}

// The old H only looked at beta's sign, so these passed even with the old Z.
TEST(hzh_flips_zero_to_one)
{
	Qubit q(0);
	q.H()->Z()->H();
	CHECK(q == Qubit(1));
}

TEST(hzh_flips_one_to_zero)
{
	Qubit q(1);
	q.H()->Z()->H();
	CHECK(q == Qubit(0));
}

TEST(z_twice_is_identity)
{
	Qubit q(0);
	q.H();
	Qubit plus = q;
	q.Z()->Z();
	CHECK(q == plus);
}

TEST(z_leaves_zero_alone)
{
	Qubit q(0);
	q.Z();
	CHECK(q == Qubit(0));
}

TEST(h_twice_is_identity)
{
	Qubit q(0);
	q.H()->H();
	CHECK(q == Qubit(0));
}

static bool has_state(const Qubit& q, const std::complex<double> alpha, const std::complex<double> beta)
{
	return q.amplitudes() == Amplitudes{alpha, beta};
}

// M prints, so silence it while measuring many times.
static bool measure(Qubit& q)
{
	std::ostringstream sink;
	std::streambuf* old = std::cout.rdbuf(sink.rdbuf());
	q.M();
	std::cout.rdbuf(old);
	return q == Qubit(1);
}

static const std::complex<double> i(0, 1);
static const double r = 1 / std::sqrt(2.0);

TEST(x_swaps_amplitudes_in_superposition)
{
	Qubit q(1);
	q.H()->X(); // (r, -r) becomes (-r, r)
	CHECK(has_state(q, -r, r));
}

TEST(y_on_basis_states)
{
	Qubit zero(0), one(1);
	zero.Y();
	one.Y();
	CHECK(has_state(zero, 0, i));
	CHECK(has_state(one, -i, 0));
}

TEST(y_on_superposition)
{
	Qubit q(0);
	q.H()->Y();
	CHECK(has_state(q, -i * r, i * r));
}

TEST(y_equals_i_x_z)
{
	Qubit y(0), xz(0);
	y.H()->Y();
	xz.H()->Z()->X();
	CHECK(has_state(y, i * xz.amplitudes().alpha, i * xz.amplitudes().beta));
}

TEST(every_gate_undoes_itself)
{
	Qubit start(0);
	start.H()->Y();
	Qubit q = start;
	q.X()->X()->Y()->Y()->Z()->Z()->H()->H();
	CHECK(q.amplitudes() == start.amplitudes());
}

TEST(equality_ignores_global_phase_only)
{
	Qubit z(1), y(0), plus(0), minus(1);
	CHECK(*z.Z() == Qubit(1)); // -|1>
	CHECK(*y.Y() == Qubit(1)); // i|1>
	CHECK(!(z.amplitudes() == Qubit(1).amplitudes()));
	plus.H();
	minus.H();
	CHECK(!(plus == minus)); // a relative phase is a real difference
	CHECK(!(Qubit(0) == Qubit(1)));
	CHECK(!(plus == Qubit(0)));
	CHECK(!(plus == Qubit(1)));
}

TEST(probabilities_always_sum_to_one)
{
	Qubit q(0);
	for (int n = 0; n < 1000; ++n)
	{
		q.H()->Y()->X()->Z();
		CHECK(near(q.probability().s0 + q.probability().s1, 1));
	}
}

TEST(measuring_collapses)
{
	for (int n = 0; n < 100; ++n)
	{
		Qubit q(0);
		q.H();
		const bool first = measure(q);
		CHECK(q == Qubit(first));
		CHECK(measure(q) == first);
	}
}

TEST(measuring_plus_is_even)
{
	// 10,000 flips: the spread is 50, so 4,600 to 5,400 is 8 sigma and won't fail by chance.
	int ones = 0;
	for (int n = 0; n < 10000; ++n)
	{
		Qubit q(0);
		q.H();
		ones += measure(q);
	}
	CHECK(ones > 4600 && ones < 5400);
}

TEST(measuring_a_basis_state_is_certain)
{
	for (int n = 0; n < 100; ++n)
	{
		Qubit zero(0), one(1);
		CHECK(!measure(zero));
		CHECK(measure(one));
	}
}

int main()
{
	return run_all();
}
