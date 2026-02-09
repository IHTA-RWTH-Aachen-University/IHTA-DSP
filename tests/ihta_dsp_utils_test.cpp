#include <IHTA/DSP/utils/ihta_interpolation.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include <filesystem>
#include <rfl.hpp>
#include <rfl/json.hpp>

struct MethodRef
{
	std::vector<float> y;
};

struct InterpolationReference
{
	std::vector<float> x;
	std::vector<float> y;
	std::vector<float> x_query;

	MethodRef pchip;
	MethodRef linear;
	MethodRef cardinal;
	MethodRef catmull_rom;
};

TEST_CASE( "IHTA::DSP::utils::Interpolator1D", "[IHTA][DSP][Required][Interpolator1D]" )
{
	SECTION( "Errors" )
	{
		std::vector<float> x = { 0.0f, 1.0f };
		std::vector<float> y = { 0.0f };

		REQUIRE_THROWS_AS( IHTA::DSP::utils::Interpolator1D<float>( x, y ), std::invalid_argument );

		std::vector<float> x_non_increasing = { 0.0f, 1.0f, 1.0f };
		std::vector<float> y_non_increasing = { 0.0f, 1.0f, 4.0f };

		REQUIRE_THROWS_AS( IHTA::DSP::utils::Interpolator1D<float>( x_non_increasing, y_non_increasing ), std::invalid_argument );
	}

	SECTION( "Linear interpolation" )
	{
		std::vector<float> x = { 0.0f, 1.0f, 2.0f };
		std::vector<float> y = { 0.0f, 1.0f, 4.0f };

		IHTA::DSP::utils::Interpolator1D<float> linear_interpolator( x, y, IHTA::DSP::utils::Interpolator1D<float>::Method::Linear );

		REQUIRE_THAT( linear_interpolator( 0.5f ), Catch::Matchers::WithinRel( 0.5f ) );
		REQUIRE_THAT( linear_interpolator( 1.5f ), Catch::Matchers::WithinRel( 2.5f ) );
		REQUIRE_THAT( linear_interpolator( -1.0f ), Catch::Matchers::WithinRel( 0.0f ) ); // Extrapolation
		REQUIRE_THAT( linear_interpolator( 3.0f ), Catch::Matchers::WithinRel( 4.0f ) );  // Extrapolation
	}

	SECTION( "Scipy Reference" )
	{
		const auto resource_path = std::filesystem::path( TEST_RESOURCES ) / "pchip_reference.json";
		REQUIRE( std::filesystem::exists( resource_path ) );

		const auto parse_result = rfl::json::load<InterpolationReference>( resource_path.string( ) );

		INFO( "parse_result: " << ( parse_result ? "Success" : "Failure" ) );
		INFO( "Error message: " << ( parse_result ? "None" : parse_result.error( ).what( ) ) );
		REQUIRE( parse_result );

		const auto scipy_reference = parse_result.value( );

		const auto pchip_interpolator =
		    IHTA::DSP::utils::Interpolator1D<float>( scipy_reference.x, scipy_reference.y, IHTA::DSP::utils::Interpolator1D<float>::Method::PCHIP );
		const auto linear_interpolator =
		    IHTA::DSP::utils::Interpolator1D<float>( scipy_reference.x, scipy_reference.y, IHTA::DSP::utils::Interpolator1D<float>::Method::Linear );
		const auto cardinal_interpolator =
		    IHTA::DSP::utils::Interpolator1D<float>( scipy_reference.x, scipy_reference.y, IHTA::DSP::utils::Interpolator1D<float>::Method::CardinalSpline );

		const auto catmull_rom_interpolator =
		    IHTA::DSP::utils::Interpolator1D<float>( scipy_reference.x, scipy_reference.y, IHTA::DSP::utils::Interpolator1D<float>::Method::CatmullRom );

		const auto pchip_results       = pchip_interpolator( scipy_reference.x_query );
		const auto linear_results      = linear_interpolator( scipy_reference.x_query );
		const auto cardinal_results    = cardinal_interpolator( scipy_reference.x_query );
		const auto catmull_rom_results = catmull_rom_interpolator( scipy_reference.x_query );

		for( size_t i = 0; i < scipy_reference.x_query.size( ); ++i )
		{
			const float xq                   = scipy_reference.x_query[i];
			const float expected_pchip       = scipy_reference.pchip.y[i];
			const float expected_linear      = scipy_reference.linear.y[i];
			const float expected_cardinal    = scipy_reference.cardinal.y[i];
			const float expected_catmull_rom = scipy_reference.catmull_rom.y[i];
			const float pchip_result         = pchip_results[i];
			const float linear_result        = linear_results[i];
			const float cardinal_result      = cardinal_results[i];
			const float catmull_rom_result   = catmull_rom_results[i];

			INFO( "Query point: " << xq );
			INFO( "PCHIP - Expected: " << expected_pchip << ", Result: " << pchip_result );
			INFO( "Linear - Expected: " << expected_linear << ", Result: " << linear_result );
			INFO( "Cardinal - Expected: " << expected_cardinal << ", Result: " << cardinal_result );
			INFO( "Catmull-Rom - Expected: " << expected_catmull_rom << ", Result: " << catmull_rom_result );
			CHECK_THAT( pchip_result, Catch::Matchers::WithinRel( expected_pchip, 1e-5f ) );
			CHECK_THAT( linear_result, Catch::Matchers::WithinRel( expected_linear, 1e-5f ) );
			CHECK_THAT( cardinal_result, Catch::Matchers::WithinRel( expected_cardinal, 1e-5f ) );
			CHECK_THAT( catmull_rom_result, Catch::Matchers::WithinRel( expected_catmull_rom, 1e-5f ) );
		}
	}
}
