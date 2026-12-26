#include "Qubit.h"
#include <iostream>
#include <random>

//Every gate is a 2x2 matrix times the amplitudes
Qubit* Qubit::apply(const Gate& g)
{
	const std::complex<double> a = amplitude_.alpha;
	const std::complex<double> b = amplitude_.beta;
	amplitude_.alpha = g.m00 * a + g.m01 * b;
	amplitude_.beta = g.m10 * a + g.m11 * b;
	return this;
}

//Pauli-X Gate: swaps the amplitudes
Qubit* Qubit::X()
{
	return apply({ 0, 1, 1, 0 });
}

//Pauli-Y Gate
Qubit* Qubit::Y()
{
	const std::complex<double> i(0, 1);
	return apply({ 0, -i, i, 0 });
}

//Pauli-Z Gate: only beta changes sign
Qubit* Qubit::Z()
{
	return apply({ 1, 0, 0, -1 });
}

//Hadamard Gate
Qubit* Qubit::H()
{
	const double r = 1 / std::sqrt(2.0);
	return apply({ r, r, r, -r });
}

//Measure
Qubit* Qubit::M()
{
	const Probability p = probability();

	//Provide Probabilities of |0>, |1> and Amplitudes alpha and beta
	std::cout << "Probabilities: |0> = " << p.s0
		<< " || |1> = " << p.s1 << "\nAmplitudes: ["
		<< amplitude_.alpha.real() << " + " << amplitude_.alpha.imag()
		<< "i, " << amplitude_.beta.real() << " + " << amplitude_.beta.imag() << "i]\n\n";

	static thread_local std::mt19937 rng(std::random_device{}());
	const bool computational_bit = std::uniform_real_distribution<double>(0, p.s0 + p.s1)(rng) >= p.s0;

	//Measuring collapses the state, so measuring again gives the same value
	*this = Qubit(computational_bit);

	std::cout << "Actual Measured Value: [" << computational_bit << "]\n";
	return this;
}
