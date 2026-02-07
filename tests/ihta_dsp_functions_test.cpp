#include <IHTA/DSP/ihta_dsp_functions.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

TEST_CASE( "IHTA::DSP::compute_minimum_phase", "[IHTA][DSP][Required][compute_minimum_phase]" )
{
	SECTION( "Short spectrum" )
	{
		// Define the magnitude spectrum
		std::valarray<float> mag_short = { 1.0f, .9f, 0.8f, 0.7f };
		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = {
			{ 1.000000000, 0.000000000 },
			{ 0.89225136, -0.105611995 },
			{ 0.800000012, 0.000000000 },
			{ 0.700000000, 0.00000000 },
		};

		// Calculate the minimum-phase spectrum
		auto complex_freq_short = IHTA::DSP::compute_minimum_phase( mag_short );

		// Check if the calculated minimum-phase spectrum is close to the expected values
		float tolerance = 0.1f;
		for( size_t i = 0; i < mag_short.size( ); ++i )
		{
			INFO( "Bin " << i << ": Calculated = " << complex_freq_short[i] << ", Expected = " << desired_values[i] );
			REQUIRE_THAT( complex_freq_short[i].real( ), Catch::Matchers::WithinRel( desired_values[i].real( ), tolerance ) );
			REQUIRE_THAT( complex_freq_short[i].imag( ), Catch::Matchers::WithinRel( desired_values[i].imag( ), tolerance ) );
		}


		// Get magnitude of the complex frequency spectrum
		std::valarray<float> mag_result( complex_freq_short.size( ) );
		for( size_t i = 0; i < complex_freq_short.size( ); ++i )
		{
			mag_result[i] = std::abs( complex_freq_short[i] );
		}

		// Check if the calculated magnitude spectrum is close to the input magnitude spectrum
		for( size_t i = 0; i < mag_short.size( ); ++i )
		{
			REQUIRE_THAT( mag_result[i], Catch::Matchers::WithinRel( mag_short[i] ) );
		}
	}

	SECTION( "Medium spectrum odd" )
	{
		// Define the magnitude spectrum
		std::valarray<float> mag_medium = { 1.00000000e+00, 6.78977847e-01, 6.67141199e-01, 6.58554971e-01, 6.48161650e-01, 6.35430813e-01,
			                                6.20356381e-01, 6.03067517e-01, 5.83750367e-01, 5.62623262e-01, 5.39925158e-01, 5.15908539e-01,
			                                4.90833044e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01 }; // 17 elements
		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = {
			{ 1.000000000, 0.000000000 },  { 0.677398086, -0.046290327 }, { 0.663436234, -0.070211887 }, { 0.650285125, -0.104037762 }, { 0.638246536, -0.112937458 },
			{ 0.621473372, -0.132450461 }, { 0.610654771, -0.109283045 }, { 0.598432064, -0.074629396 }, { 0.583651602, -0.010739040 }, { 0.562528014, 0.010350371 },
			{ 0.535774946, 0.066815540 },  { 0.507840395, 0.090883337 },  { 0.480051786, 0.102310210 },  { 0.457847774, 0.081015967 },  { 0.459121674, 0.073453918 },
			{ 0.462378263, 0.048933793 },  { 0.463878572, 0.031699367 },
		};

		// Calculate the minimum-phase spectrum
		auto complex_freq_medium = IHTA::DSP::compute_minimum_phase( mag_medium );

		// Check if the calculated minimum-phase spectrum is close to the expected values
		float tolerance = 0.1f;
		for( size_t i = 0; i < mag_medium.size( ); ++i )
		{
			INFO( "Index " << i << ": Calculated = " << complex_freq_medium[i] << ", Expected = " << desired_values[i] );
			REQUIRE_THAT( complex_freq_medium[i].real( ), Catch::Matchers::WithinAbs( desired_values[i].real( ), tolerance ) );
			REQUIRE_THAT( complex_freq_medium[i].imag( ), Catch::Matchers::WithinAbs( desired_values[i].imag( ), tolerance ) );
		}


		// Get magnitude of the complex frequency spectrum
		std::valarray<float> mag_result( complex_freq_medium.size( ) );
		for( size_t i = 0; i < complex_freq_medium.size( ); ++i )
		{
			mag_result[i] = std::abs( complex_freq_medium[i] );
		}

		// Check if the calculated magnitude spectrum is close to the input magnitude spectrum
		for( size_t i = 0; i < mag_medium.size( ); ++i )
		{
			REQUIRE_THAT( mag_result[i], Catch::Matchers::WithinRel( mag_medium[i] ) );
		}
	}

	SECTION( "Medium spectrum even" )
	{
		std::valarray<float> mag_medium = { 1.00000000e+00, 6.78977847e-01, 6.67141199e-01, 6.58554971e-01, 6.48161650e-01, 6.35430813e-01,
			                                6.20356381e-01, 6.03067517e-01, 5.83750367e-01, 5.62623262e-01, 5.39925158e-01, 5.15908539e-01,
			                                4.90833044e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01 }; // 18 elements

		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = {
			{ 1.000000000, 0.000000000 },  { 0.677424967, -0.045895379 }, { 0.662827730, -0.075741559 }, { 0.650410235, -0.103252873 }, { 0.636315644, -0.123352706 },
			{ 0.621537149, -0.132150844 }, { 0.607881129, -0.123784207 }, { 0.598368943, -0.075133592 }, { 0.582960248, -0.030362129 }, { 0.562623262, 0.000000004 },
			{ 0.539194346, 0.028082686 },  { 0.511889040, 0.064274825 },  { 0.480962515, 0.097939476 },  { 0.454794109, 0.096698031 },  { 0.456462651, 0.088487372 },
			{ 0.459209979, 0.072899751 },  { 0.461954147, 0.052787658 },  { 0.463896990, 0.031428915 },
		};

		// Calculate the minimum-phase spectrum
		auto complex_freq_medium = IHTA::DSP::compute_minimum_phase( mag_medium );

		// Check if the calculated minimum-phase spectrum is close to the expected values
		float tolerance = 0.1f;
		for( size_t i = 0; i < mag_medium.size( ); ++i )
		{
			INFO( "Index: " << i << ", Calculated: " << complex_freq_medium[i] << ", Desired: " << desired_values[i] );
			REQUIRE_THAT( complex_freq_medium[i].real( ), Catch::Matchers::WithinAbs( desired_values[i].real( ), tolerance ) );
			REQUIRE_THAT( complex_freq_medium[i].imag( ), Catch::Matchers::WithinAbs( desired_values[i].imag( ), tolerance ) );
		}


		// Get magnitude of the complex frequency spectrum
		std::valarray<float> mag_result( complex_freq_medium.size( ) );
		for( size_t i = 0; i < complex_freq_medium.size( ); ++i )
		{
			mag_result[i] = std::abs( complex_freq_medium[i] );
		}

		// Check if the calculated magnitude spectrum is close to the input magnitude spectrum
		for( size_t i = 0; i < mag_medium.size( ); ++i )
		{
			REQUIRE_THAT( mag_result[i], Catch::Matchers::WithinRel( mag_medium[i] ) );
		}
	}

	SECTION( "Long spectrum" )
	{
		std::valarray<float> mag_long = {
			1.00000000e+00, 6.78977847e-01, 6.67141199e-01, 6.58554971e-01, 6.48161650e-01, 6.35430813e-01, 6.20356381e-01, 6.03067517e-01,
			5.83750367e-01, 5.62623262e-01, 5.39925158e-01, 5.15908539e-01, 4.90833044e-01, 4.64960396e-01, 4.38549578e-01, 4.11852419e-01,
			3.85109723e-01, 3.58547807e-01, 3.32375735e-01, 3.06782812e-01, 2.81937093e-01, 2.57983983e-01, 2.35045880e-01, 2.13221923e-01,
			1.92588478e-01, 1.73200056e-01, 1.55090421e-01, 1.38274193e-01, 1.22748591e-01, 1.08495340e-01, 9.54827294e-02, 8.36676881e-02,
			7.29978159e-02, 6.34134114e-02, 5.48493564e-02, 4.72368710e-02, 4.05051149e-02, 3.45826112e-02, 2.93984748e-02, 2.48834733e-02,
			2.09708642e-02, 1.75970886e-02, 1.47022717e-02, 1.22305844e-02, 1.01304585e-02, 8.35468620e-03, 6.86041405e-03, 5.60905412e-03,
			4.56612790e-03, 3.70105612e-03, 2.98691192e-03, 2.40014936e-03, 1.92031846e-03, 1.52977440e-03, 1.21339061e-03, 9.58281336e-04,
			7.53536937e-04, 5.89977193e-04, 4.59922856e-04, 3.56988225e-04, 2.75893806e-04, 2.12299579e-04, 1.62658005e-04, 1.24085462e-04
		};
		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = {
			{ 1.000000000, 0.000000000 },   { 0.660314441, -0.158100456 },  { 0.600325406, -0.291009992 },  { 0.516258597, -0.408866346 },
			{ 0.409698397, -0.502255619 },  { 0.288235962, -0.566297054 },  { 0.160559684, -0.599218309 },  { 0.035140343, -0.602042854 },
			{ -0.080649376, -0.578152359 }, { -0.181143776, -0.532664895 }, { -0.262699127, -0.471707881 }, { -0.323742151, -0.401687205 },
			{ -0.364564180, -0.328648776 }, { -0.386947989, -0.257797301 }, { -0.393698216, -0.193203106 }, { -0.388151109, -0.137699395 },
			{ -0.373727083, -0.092938460 }, { -0.353565574, -0.059564468 }, { -0.330259591, -0.037446555 }, { -0.305685490, -0.025924373 },
			{ -0.280912638, -0.024012813 }, { -0.256171227, -0.030529324 }, { -0.230872557, -0.044095721 }, { -0.203705549, -0.062989213 },
			{ -0.172895253, -0.084838383 }, { -0.136768013, -0.106267445 }, { -0.094732277, -0.122795917 }, { -0.048469052, -0.129500985 },
			{ -0.002517851, -0.122722760 }, { 0.036762532, -0.102077201 },  { 0.063742317, -0.071090564 },  { 0.075740971, -0.035546962 },
			{ 0.072997816, 0.000000000 },   { 0.057405595, 0.026941760 },   { 0.036616307, 0.040837456 },   { 0.016005728, 0.044442531 },
			{ -0.000830851, 0.040496595 },  { -0.012122197, 0.032388411 },  { -0.017957166, 0.023276825 },  { -0.019649321, 0.015267329 },
			{ -0.018826477, 0.009238010 },  { -0.016811706, 0.005198465 },  { -0.014441226, 0.002758222 },  { -0.012144645, 0.001447341 },
			{ -0.010093648, 0.000862819 },  { -0.008324803, 0.000706004 },  { -0.006816735, 0.000772917 },  { -0.005531113, 0.000931817 },
			{ -0.004431168, 0.001101943 },  { -0.003488068, 0.001237416 },  { -0.002681434, 0.001315885 },  { -0.001997445, 0.001330763 },
			{ -0.001426309, 0.001285794 },  { -0.000959962, 0.001191085 },  { -0.000590372, 0.001060084 },  { -0.000308531, 0.000907255 },
			{ -0.000104107, 0.000746311 },  { 0.000034378, 0.000588975 },   { 0.000119037, 0.000444251 },   { 0.000161932, 0.000318149 },
			{ 0.000174391, 0.000213788 },   { 0.000166427, 0.000131807 },   { 0.000146367, 0.000070952 },   { 0.000120675, 0.000028893 },
		};

		// Calculate the minimum-phase spectrum
		auto complex_freq_long = IHTA::DSP::compute_minimum_phase( mag_long );

		// Get magnitude of the complex frequency spectrum
		std::valarray<float> mag_result( complex_freq_long.size( ) );
		for( size_t i = 0; i < complex_freq_long.size( ); ++i )
		{
			mag_result[i] = std::abs( complex_freq_long[i] );
		}

		// Check if the calculated magnitude spectrum is close to the input magnitude spectrum
		for( size_t i = 0; i < mag_long.size( ); ++i )
		{
			REQUIRE_THAT( mag_result[i], Catch::Matchers::WithinRel( mag_long[i] ) );
		}
	}
}
