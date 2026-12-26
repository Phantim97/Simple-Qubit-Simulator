#pragma once
#include <cmath>
#include <complex>

//Probability of a State
struct Probability
{
	double s0 = .5;
	double s1 = .5;
};

struct Amplitudes
{
	std::complex<double> alpha = { 0,0 };
	std::complex<double> beta = { 0 ,0 };

	//Gates round a little, so compare with a tolerance
	bool operator==(const Amplitudes& other) const
	{
		constexpr double tolerance = 1e-9;
		return std::abs(this->alpha - other.alpha) < tolerance && std::abs(this->beta - other.beta) < tolerance;
	}
};

//2x2 matrix, row by row
struct Gate
{
	std::complex<double> m00, m01;
	std::complex<double> m10, m11;
};

class Qubit
{
private:
	//Note |psi> = a|0> + b|1> where |a|^2 + |b|^2 = 1 (alpha and beta)
	Amplitudes amplitude_;

	Qubit* apply(const Gate& g);
public:
	Qubit(const bool state)
	{
		if (state)
		{
			amplitude_.beta = 1;
		}
		else
		{
			amplitude_.alpha = 1;
		}
	}

	Qubit* X();
	Qubit* Y();
	Qubit* Z();
	Qubit* H();

	//Measure: picks 0 or 1 by probability, and the qubit stays in that state
	Qubit* M();

	const Amplitudes& amplitudes() const
	{
		return amplitude_;
	}

	//Always follows from the amplitudes: |a|^2 and |b|^2
	Probability probability() const
	{
		return { std::norm(amplitude_.alpha), std::norm(amplitude_.beta) };
	}

	//Same physical state: |1>, -|1> and i|1> can't be told apart by any measurement, so they are equal.
	//Compare amplitudes() to see the phase. a1*b2 - a2*b1 is 0 only when one state is a multiple of the other.
	bool operator==(const Qubit& q) const
	{
		return std::abs(amplitude_.alpha * q.amplitude_.beta - q.amplitude_.alpha * amplitude_.beta) < 1e-9;
	}
};
