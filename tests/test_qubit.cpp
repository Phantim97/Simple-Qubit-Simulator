#include "Qubit.h"
#include "test.h"

// Qubit only exposes operator==, so each test compares against a qubit whose state is known.
// |+> = H|0> = (1, 1)/sqrt(2) and |-> = H|1> = (1, -1)/sqrt(2).

TEST(z_turns_plus_into_minus)
{
	Qubit q(0);
	q.H()->Z();
	Qubit minus(1);
	minus.H();
	CHECK(q == minus);
}

// H only looks at beta's sign, so these passed even with the old Z.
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

int main()
{
	return run_all();
}
