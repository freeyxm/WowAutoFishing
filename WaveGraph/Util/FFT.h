#pragma once
#include <vector>
#include <bitset>
#include <complex>

class FFT
{
public:
	FFT();
	~FFT();

	static void DoFFT(unsigned long &ulN, std::vector<std::complex<double> >& vecList);
};

