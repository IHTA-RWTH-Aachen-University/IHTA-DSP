#include "IHTA/DSP/ihta_ndaudio.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

using namespace IHTA::DSP;

TEST_CASE( "IHTA_DSP::IHTANDAudio", "[Required][IHTANDAudio]" )
{
	SECTION( "Constructor single Channel" )
	{
		IHTANDAudio<float> audio( 16 );

		REQUIRE( audio.n_channels( ) == 1 );
		REQUIRE( audio.n_samples( ) == 16 );
		REQUIRE( audio.data_size( ) == 16 );
		const auto shape = audio.shape( );
		REQUIRE( shape.size( ) == 1 );
		REQUIRE_THAT( audio.shape( ), Catch::Matchers::Equals( std::vector<size_t> { 16 } ) );
		const auto channel_shape = audio.channel_shape( );
		REQUIRE( channel_shape.size( ) == 0 );
		REQUIRE_THAT( audio.channel_shape( ), Catch::Matchers::Equals( std::vector<size_t> { } ) );
		REQUIRE( audio.strides( ).size( ) == 1 );
		REQUIRE_THAT( audio.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 1 } ) );
	}
	SECTION( "Constructor multi-channel" )
	{
		IHTANDAudio<float> audio( 16, { 2, 3 } );

		REQUIRE( audio.n_channels( ) == 6 );
		REQUIRE( audio.n_samples( ) == 16 );
		REQUIRE( audio.data_size( ) == 16 * 2 * 3 );
		const auto shape = audio.shape( );
		REQUIRE( shape.size( ) == 3 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3, 16 } ) );
		const auto channel_shape = audio.channel_shape( );
		REQUIRE( channel_shape.size( ) == 2 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3 } ) );
		REQUIRE( audio.strides( ).size( ) == 3 );
		REQUIRE_THAT( audio.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 48, 16, 1 } ) );
	}
	SECTION( "View from Audio" )
	{
		IHTANDAudio<float> audio( 16, { 2, 3 } );
		const auto view = audio.view( );
		REQUIRE( view.n_channels( ) == audio.n_channels( ) );
		REQUIRE( view.n_samples( ) == audio.n_samples( ) );
		REQUIRE( view.data_size( ) == audio.data_size( ) );
		REQUIRE_THAT( view.shape( ), Catch::Matchers::Equals( audio.shape( ) ) );
		REQUIRE_THAT( view.channel_shape( ), Catch::Matchers::Equals( audio.channel_shape( ) ) );
		REQUIRE_THAT( view.strides( ), Catch::Matchers::Equals( audio.strides( ) ) );
	}
}

TEST_CASE( "IHTA_DSP::IHTANDAudioView", "[Required][IHTANDAudioView]" )
{
	SECTION( "Constructor with shape" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		REQUIRE( audio_view.n_channels( ) == 6 );
		REQUIRE( audio_view.n_samples( ) == 16 );
		REQUIRE( audio_view.data_size( ) == 16 * 2 * 3 );
		const auto shape = audio_view.shape( );
		REQUIRE( shape.size( ) == 3 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3, 16 } ) );
		const auto channel_shape = audio_view.channel_shape( );
		REQUIRE( channel_shape.size( ) == 2 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 3 } ) );
		REQUIRE( audio_view.strides( ).size( ) == 3 );
		REQUIRE_THAT( audio_view.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 48, 16, 1 } ) );
	}

	SECTION( "Constructor with shape and strides" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.get( ), { 2, 16 }, { 48, 1 } );

		REQUIRE( audio_view.n_channels( ) == 2 );
		REQUIRE( audio_view.n_samples( ) == 16 );
		REQUIRE( audio_view.data_size( ) == 32 );
		const auto shape = audio_view.shape( );
		REQUIRE( shape.size( ) == 2 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, 16 } ) );
		const auto channel_shape = audio_view.channel_shape( );
		REQUIRE( channel_shape.size( ) == 1 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2 } ) );
		REQUIRE( audio_view.strides( ).size( ) == 2 );
		REQUIRE_THAT( audio_view.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 48, 1 } ) );
	}
}