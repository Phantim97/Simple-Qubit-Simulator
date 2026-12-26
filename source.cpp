#include <iostream>
#include "Qubit.h"

int main()
{
	Qubit q(0);

	q.M()->H()->Y()->Z()->Y()->H()->M();

	//Measure a qubit in superposition 5 times
	//Measuring collapses it, so each run needs a fresh one
	constexpr int n = 5;
	for (int i = 0; i < n; i++)
	{
		Qubit q2(0);
		q2.H()->M();
	}
	
	return 0;
}
