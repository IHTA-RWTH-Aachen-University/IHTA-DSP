#include <IHTA/DSP/ihta_dsp_functions.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

TEST_CASE( "IHTA::DSP::compute_minimum_phase", "[IHTA][DSP][Required][compute_minimum_phase]" )
{
	SECTION( "Short spectrum" )
	{
		// Define the magnitude spectrum
		std::valarray<float> mag_short = { 1.0f, .9f, 0.8f, 0.7f };
		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = { { 0.9999999999999999, 0.0 },
			                                                  { 0.8922513587745854, -0.11784529165352975 },
			                                                  { 0.7919399354000062, -0.11327461639146583 },
			                                                  { 0.6999999999999998, 0.0 } };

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

	SECTION( "Short complex spectrum" )
	{
		// Define the magnitude spectrum
		std::valarray<std::complex<float>> mag_short = { std::polar( 1.0f, 1.0f ), std::polar( 0.9f, 2.0f ), std::polar( 0.8f, 3.0f ), std::polar( 0.7f, 4.0f ) };
		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = { { 0.9999999999999999, 0.0 },
			                                                  { 0.8922513587745854, -0.11784529165352975 },
			                                                  { 0.7919399354000062, -0.11327461639146583 },
			                                                  { 0.6999999999999998, 0.0 } };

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
			REQUIRE_THAT( mag_result[i], Catch::Matchers::WithinRel( std::abs( mag_short[i] ) ) );
		}
	}

	SECTION( "Medium spectrum odd" )
	{
		// Define the magnitude spectrum
		std::valarray<float> mag_medium = { 1.00000000e+00, 6.78977847e-01, 6.67141199e-01, 6.58554971e-01, 6.48161650e-01, 6.35430813e-01,
			                                6.20356381e-01, 6.03067517e-01, 5.83750367e-01, 5.62623262e-01, 5.39925158e-01, 5.15908539e-01,
			                                4.90833044e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01, 4.64960396e-01 }; // 17 elements
		// Define the exptected values for the minimum-phase spectrum
		std::valarray<std::complex<float>> desired_values = { { 1.0, 0.0 },
			                                                  { 0.6472205549791338, -0.20522297612415974 },
			                                                  { 0.6661970253499983, -0.03548102053170609 },
			                                                  { 0.648059250532208, -0.11710618100016554 },
			                                                  { 0.6443891808687731, -0.06982913510844915 },
			                                                  { 0.6241197781841931, -0.1193600460336475 },
			                                                  { 0.6130345859340264, -0.09502965798167423 },
			                                                  { 0.5897713496319812, -0.1259372272754042 },
			                                                  { 0.5736298805389255, -0.10822777427967745 },
			                                                  { 0.5487966392714265, -0.12396444517646382 },
			                                                  { 0.5292868181228875, -0.10665195920691958 },
			                                                  { 0.5046304507523288, -0.10728340405960196 },
			                                                  { 0.4831667516651989, -0.08641161477258605 },
			                                                  { 0.460697606768859, -0.06281627946577609 },
			                                                  { 0.46399970179073824, -0.029873844522970434 },
			                                                  { 0.4646461852066545, -0.01709071155277106 },
			                                                  { 0.46496039599999994, 0.0 } };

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
		std::valarray<std::complex<float>> desired_values = { { 1.0, 0.0 },
			                                                  { 0.6470227429811864, -0.2058457839788241 },
			                                                  { 0.6661361230043431, -0.03660662551916284 },
			                                                  { 0.6477144722482779, -0.11899837086677054 },
			                                                  { 0.6441448596924112, -0.07204806911060392 },
			                                                  { 0.6235134995270035, -0.12248768924847213 },
			                                                  { 0.6125184627445341, -0.09830143561764267 },
			                                                  { 0.5888290208398693, -0.1302720778881885 },
			                                                  { 0.5728045988927655, -0.11251392118281536 },
			                                                  { 0.5475148452198311, -0.12950841365496354 },
			                                                  { 0.5281922221781891, -0.11194709764791409 },
			                                                  { 0.5031294343855506, -0.1141156994807913 },
			                                                  { 0.48198219739582043, -0.09279137069686084 },
			                                                  { 0.45947847343246007, -0.07118779600923765 },
			                                                  { 0.46339729329708756, -0.03809354818613935 },
			                                                  { 0.46407738584431113, -0.028641749185186954 },
			                                                  { 0.4648154294070762, -0.011609755966085128 },
			                                                  { 0.46496039599999994, 0.0 } };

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
		std::valarray<std::complex<float>> desired_values = { { 0.9999994268035786, 0.0 },
			                                                  { 0.6269196272937259, -0.26073354439121743 },
			                                                  { 0.6502359752083355, -0.14923069261362895 },
			                                                  { 0.5954399152180937, -0.28132766635361933 },
			                                                  { 0.5820801783610783, -0.28512362607204983 },
			                                                  { 0.5128287354747789, -0.37520442544599714 },
			                                                  { 0.4814353314166788, -0.39123065268128787 },
			                                                  { 0.40187713531076613, -0.44964945257062394 },
			                                                  { 0.3600325291472085, -0.45950029260380776 },
			                                                  { 0.27733197007078003, -0.48952163887508915 },
			                                                  { 0.23230176817454662, -0.48739574298751276 },
			                                                  { 0.1536308615144409, -0.4925025824248913 },
			                                                  { 0.11179991022354185, -0.47793043212889097 },
			                                                  { 0.04301007295485117, -0.46296652911070074 },
			                                                  { 0.00907979285168993, -0.43845526405285373 },
			                                                  { -0.04604924134670755, -0.4092696727353651 },
			                                                  { -0.0694848742734595, -0.37878906528323264 },
			                                                  { -0.10946168539255796, -0.3414301065841322 },
			                                                  { -0.12188097339518172, -0.3092224513372957 },
			                                                  { -0.14725773361075217, -0.2691296218283515 },
			                                                  { -0.14980484849831183, -0.23884502525394102 },
			                                                  { -0.1626239514841208, -0.20027262259799744 },
			                                                  { -0.1574971105303273, -0.17447399392303864 },
			                                                  { -0.16061603835956628, -0.1402356597181987 },
			                                                  { -0.15042745078348452, -0.1202575408858637 },
			                                                  { -0.14688888589330945, -0.0917708841334888 },
			                                                  { -0.13413424824106893, -0.07785261513416426 },
			                                                  { -0.12669276662351606, -0.055395724710607705 },
			                                                  { -0.11340451063043949, -0.046974786932748036 },
			                                                  { -0.10425289659535511, -0.030042792286040395 },
			                                                  { -0.09184737407952072, -0.026096248994493178 },
			                                                  { -0.08252863996371587, -0.013758851853091222 },
			                                                  { -0.07181134317174534, -0.013107943553256365 },
			                                                  { -0.06326734521568327, -0.004301866861819053 },
			                                                  { -0.05453839180841243, -0.005832991776139659 },
			                                                  { -0.04723486625558177, 0.0004391349292919254 },
			                                                  { -0.040436915678211706, -0.002351499056444703 },
			                                                  { -0.034511920603358504, 0.0022110225702346026 },
			                                                  { -0.029376089756630745, -0.0011514906859397059 },
			                                                  { -0.024775448245791587, 0.0023171968522263525 },
			                                                  { -0.020939548146070144, -0.0011503835451359412 },
			                                                  { -0.017520542712987475, 0.0016412641222500746 },
			                                                  { -0.014611084186708978, -0.0016384082069582778 },
			                                                  { -0.012209372546234637, 0.0007243288142628757 },
			                                                  { -0.009891965017851112, -0.0021878798598845006 },
			                                                  { -0.008353901440706406, -0.00014105899392796717 },
			                                                  { -0.006366127128547484, -0.0025591454732852015 },
			                                                  { -0.005549336662099405, -0.0008207466002035924 },
			                                                  { -0.0037366159141876756, -0.002626442527372541 },
			                                                  { -0.003481698586801543, -0.0012582636560372062 },
			                                                  { -0.001843168315263835, -0.0023524887007403406 },
			                                                  { -0.001940873962775834, -0.001414713107274257 },
			                                                  { -0.0006192348495179661, -0.0018199732177052175 },
			                                                  { -0.0008408711292782894, -0.0012806667890122858 },
			                                                  { 2.929354314121224e-05, -0.0012158313405120635 },
			                                                  { -0.00016439234471313235, -0.0009466453769512162 },
			                                                  { 0.00027404452762641585, -0.0007007198596767628 },
			                                                  { 0.00015269108789858765, -0.0005789395808520059 },
			                                                  { 0.00030569712618400136, -0.0003544068780491627 },
			                                                  { 0.0002471497872132411, -0.00030308822863600593 },
			                                                  { 0.0002716934331219445, -0.0001706136939136349 },
			                                                  { 0.0001925988689792102, -0.00010678687959145283 },
			                                                  { 9.264038494022353e-05, -2.6187996471027652e-05 },
			                                                  { -5.578780679638129e-05, 0.0 } };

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

TEST_CASE( "IHTA::DSP::linspace", "[IHTA][DSP][Required][linspace]" )
{
	SECTION( "Random parameters" )
	{
		// Generate random values for the start, end, and number of steps
		const auto begin = GENERATE( take( 2, random( -100.f, 100.f ) ) );
		const auto end   = GENERATE_REF( take( 2, random( begin + 1, 101.f ) ) );
		const auto steps = GENERATE( take( 2, random( 1, 100 ) ) );

		// Call the linspace function with the generated parameters
		const auto values = IHTA::DSP::linspace<float>( begin, end, steps );

		// Check if the generated values are correct
		REQUIRE( values.size( ) == steps );
		CHECK_THAT( values[0], Catch::Matchers::WithinRel( begin ) );
		CHECK_THAT( values[values.size( ) - 1], Catch::Matchers::WithinRel( end ) );

		// Check if the values are evenly spaced
		if( steps > 1 )
		{
			const auto step_size = ( end - begin ) / ( steps - 1 );
			for( size_t i = 1; i < values.size( ); ++i )
			{
				CHECK_THAT( values[i] - values[i - 1], Catch::Matchers::WithinRel( step_size, 1000 * std::numeric_limits<float>::epsilon( ) ) );
			}
		}
	}
	SECTION( "Fixed parameters" )
	{
		const auto values = IHTA::DSP::linspace<float>( 1.f, 2.f, 5 );

		REQUIRE( values.size( ) == 5 );
		CHECK_THAT( values[0], Catch::Matchers::WithinRel( 1.f ) );
		CHECK_THAT( values[1], Catch::Matchers::WithinRel( 1.25f ) );
		CHECK_THAT( values[2], Catch::Matchers::WithinRel( 1.5f ) );
		CHECK_THAT( values[3], Catch::Matchers::WithinRel( 1.75f ) );
		CHECK_THAT( values[4], Catch::Matchers::WithinRel( 2.f ) );
	}
}

TEST_CASE( "IHTA::DSP::arg", "[IHTA][DSP][Required][arg]" )
{
	std::valarray<std::complex<float>> complex_array( 5 );

	for( size_t i = 0; i < complex_array.size( ); ++i )
	{
		complex_array[i] = std::polar( 1.0f, static_cast<float>( i ) * 0.5f * std::numbers::pi_v<float> ); // Create complex numbers with magnitude 1 and varying angles
	}

	std::valarray<float> angles = IHTA::DSP::arg( complex_array, true );

	for( size_t i = 0; i < complex_array.size( ); ++i )
	{
		float expected_angle = static_cast<float>( i ) * 0.5f * std::numbers::pi_v<float>;
		CHECK_THAT( angles[i], Catch::Matchers::WithinRel( expected_angle ) );
	}
}


TEST_CASE( "IHTA::DSP::interpolate_spectrum", "[IHTA][DSP][Required][interpolate_spectrum]" )
{
	const auto old_freqs = IHTA::DSP::linspace<float>( 0.f, 1000.f, 11 ); // 11 points from 0 to 1000 Hz aka sampling rate of 2000 Hz
	const auto new_freqs =
	    IHTA::DSP::linspace<float>( 0.f, 1200.f, 21 ); // 21 points from 0 to 1200 Hz aka sampling rate of 2400 Hz -> force extrapolation for frequencies above 1000 Hz

	const auto reference_function = []( float freq )
	{
		return std::polar( 0.5f + 0.5f * std::sin( freq * std::numbers::pi_v<float> / 1000.f ),
		                   freq * 0.01f ); // Create a spectrum with magnitude 1 and phase linearly increasing with frequency
	};

	std::valarray<std::complex<float>> old_spectrum( old_freqs.size( ) );
	for( size_t i = 0; i < old_freqs.size( ); ++i )
	{
		old_spectrum[i] = reference_function( old_freqs[i] );
	}

	std::valarray<std::complex<float>> reference_spectrum( new_freqs.size( ) );
	for( size_t i = 0; i < new_freqs.size( ); ++i )
	{
		reference_spectrum[i] = reference_function( new_freqs[i] );
	}

	std::valarray<std::complex<float>> interpolated_spectrum = IHTA::DSP::interpolate_spectrum( old_spectrum, old_freqs, new_freqs );

	const float tolerance = 5e-3f;

	for( size_t i = 0; i < new_freqs.size( ); ++i )
	{
		if( new_freqs[i] > old_freqs[old_freqs.size( ) - 1] ) // extrapolation case
		{
			INFO( "Frequency: " << new_freqs[i] << " Hz, Interpolated: " << interpolated_spectrum[i] << ", Reference: " << reference_spectrum[i] );

			const auto last_orig_value = old_spectrum[old_spectrum.size( ) - 1];
			CHECK_THAT( interpolated_spectrum[i].real( ), Catch::Matchers::WithinAbs( last_orig_value.real( ), tolerance ) );
			CHECK_THAT( interpolated_spectrum[i].imag( ), Catch::Matchers::WithinAbs( last_orig_value.imag( ), tolerance ) );

			CHECK_THAT( std::abs( interpolated_spectrum[i] ), Catch::Matchers::WithinAbs( std::abs( last_orig_value ), tolerance ) );
			CHECK_THAT( std::arg( interpolated_spectrum[i] ), Catch::Matchers::WithinAbs( std::arg( last_orig_value ), tolerance ) );
		}
		else
		{
			INFO( "Frequency: " << new_freqs[i] << " Hz, Interpolated: " << interpolated_spectrum[i] << ", Reference: " << reference_spectrum[i] );
			CHECK_THAT( interpolated_spectrum[i].real( ), Catch::Matchers::WithinAbs( reference_spectrum[i].real( ), tolerance ) );
			CHECK_THAT( interpolated_spectrum[i].imag( ), Catch::Matchers::WithinAbs( reference_spectrum[i].imag( ), tolerance ) );

			CHECK_THAT( std::abs( interpolated_spectrum[i] ), Catch::Matchers::WithinAbs( std::abs( reference_spectrum[i] ), tolerance ) );
			CHECK_THAT( std::arg( interpolated_spectrum[i] ), Catch::Matchers::WithinAbs( std::arg( reference_spectrum[i] ), tolerance ) );
		}
	}
}