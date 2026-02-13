#include "IHTA/DSP/ihta_dsp_functions.hpp"

#include <IHTA/FFT/fft.hpp>


std::valarray<std::complex<float>> IHTA::DSP::compute_minimum_phase( const std::valarray<float>& X )
{
	// X contains values from 0 Hz to Nyquist  Linear!!!
	// We need the full FFT length N = 2*(InputSize - 1)
	size_t num_bins = X.size( );
	if( num_bins < 2 )
		return std::valarray<std::complex<float>>( X.size( ) ); // Safety check

	size_t N = 2 * ( num_bins - 1 );

	// Step 1: Adjust the magnitude spectrum to be strictly positive
	float epsilon = 10000 * std::numeric_limits<float>::epsilon( ); // Offset for numerical stability

	// Generate the full, symmetric spectrum for the IFFT
	std::valarray<std::complex<float>> logM_full( N );

	// Fill positive frequencies (0 Hz to Nyquist)
	for( size_t i = 0; i < num_bins; i++ )
	{
		// Logarithm of the magnitude
		float val    = std::log( X[i] + epsilon );
		logM_full[i] = std::complex<float>( val, 0.0f );
	}

	// Step 2: Compute the logarithm of the adjusted spectrum
	// Negative frequencies (mirroring)
	// Mirror the values excluding DC and Nyquist to the end of the array.
	for( size_t i = 1; i < num_bins - 1; i++ )
	{
		logM_full[N - i] = logM_full[i];
	}

	// Step 3: Compute the real cepstrum using ITAFFT
	auto cepstrum_complex = IHTA::FFT::ifft( logM_full );

	// We extract the real part (imaginary part is numerical noise ~0)
	std::valarray<float> cepstrum( N );
	for( size_t i = 0; i < N; ++i )
	{
		cepstrum[i] = std::real( cepstrum_complex[i] );
	}

	// Step 4: Apply Hilbert windowing (causalization)
	// Apply window in time domain:
	// DC=1, Positive=2, Nyquist=1, Negative=0
	std::valarray<float> wn( 0.0f, N );

	wn[0] = 1.0f; // DC

	// Positive time: indices 1 to just before Nyquist
	// Nyquist index in the time domain is at N/2 (or num_bins - 1)
	for( size_t i = 1; i < num_bins - 1; i++ )
	{
		wn[i] = 2.0f;
	}

	// Nyquist Element
	wn[num_bins - 1] = 1.0f;

	// Apply the symmetric weighting window
	for( size_t i = 0; i < N; i++ )
	{
		cepstrum[i] *= wn[i];
	}

	// Step 5: Compute the minimum-phase spectrum
	auto analytic_spectrum = IHTA::FFT::fft( cepstrum );

	// Step 7: Rescale to match the original magnitude spectrum
	std::valarray<std::complex<float>> Yhat( num_bins );

	for( size_t i = 0; i < num_bins; i++ )
	{
		float mag = X[i];

		float phase = std::imag( analytic_spectrum[i] );

		Yhat[i] = std::polar( mag, phase );
	}

	return Yhat;
}
