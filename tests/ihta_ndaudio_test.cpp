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
	SECTION( "Iterators/range access" )
	{
		const size_t n_samples    = 4;
		const size_t channel_jump = 10;
		IHTANDAudio<float> audio( n_samples, { 2, 3 } );

		size_t channel_index = 0;
		for( auto& channel: audio )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * channel_jump + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio.n_channels( ) );

		channel_index = 0;
		for( auto& channel: audio )
		{
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio.n_channels( ) );
	}
	SECTION( "C-array conversion" )
	{
		IHTANDAudio<float> audio( 4, { 2, 3 } );
		size_t count = 0;
		for( auto& channel: audio )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( count++ );
			}
		}

		auto carray          = audio.to_carray( );
		count                = 0;
		size_t channel_count = 0;
		for( const auto& shape: audio.channel_shape( ) )
		{
			for( size_t i = 0; i < shape; ++i )
			{
				for( size_t j = 0; j < audio.n_samples( ); ++j )
				{
					REQUIRE( carray[channel_count][j] == static_cast<float>( count ) );
					++count;
				}
				++channel_count;
			}
		}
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

	SECTION( "Iterators/range access" )
	{
		const size_t n_samples    = 4;
		const size_t channel_jump = 10;
		std::vector<float> data( n_samples * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.data( ), { 2, 3, n_samples } );

		size_t channel_index = 0;
		for( auto& channel: audio_view )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * channel_jump + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );

		channel_index = 0;
		for( auto& channel: audio_view )
		{
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
				CHECK( data[channel_index * 4 + i] == static_cast<float>( channel_index * channel_jump + i ) );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );
	}

	SECTION( "C-array conversion" )
	{
		IHTANDAudio<float> audio( 4, { 2, 3 } );
		size_t count = 0;
		for( auto& channel: audio )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( count++ );
			}
		}

		auto carray          = audio.to_carray( );
		count                = 0;
		size_t channel_count = 0;
		for( const auto& shape: audio.channel_shape( ) )
		{
			for( size_t i = 0; i < shape; ++i )
			{
				for( size_t j = 0; j < audio.n_samples( ); ++j )
				{
					REQUIRE( carray[channel_count][j] == static_cast<float>( count ) );
					++count;
				}
				++channel_count;
			}
		}
	}
}

TEST_CASE( "IHTA_DSP::IHTANDAudioChannel", "[Required][IHTANDAudioChannel]" )
{
	SECTION( "Constructor and properties" )
	{
		auto data = std::make_unique<float[]>( 16 );
		IHTANDAudioChannel<float> channel( data.get( ), 16 );

		REQUIRE( channel.n_samples( ) == 16 );
		REQUIRE( channel.data( ) == data.get( ) );
	}

	SECTION( "operator[], exceptions" )
	{
		auto data = std::make_unique<float[]>( 16 );
		IHTANDAudioChannel<float> channel( data.get( ), 16 );

		REQUIRE_THROWS_AS( channel[16], std::out_of_range );
		REQUIRE_THROWS_AS( channel[100], std::out_of_range );
		REQUIRE_NOTHROW( channel[15] );
		REQUIRE_NOTHROW( channel[0] );
	}

	SECTION( "operator[], data access and modification" )
	{
		auto data = std::make_unique<float[]>( 16 );
		IHTANDAudioChannel<float> channel( data.get( ), 16 );

		for( size_t i = 0; i < 16; ++i )
		{
			channel[i] = static_cast<float>( i );
		}
		for( size_t i = 0; i < 16; ++i )
		{
			REQUIRE( channel[i] == static_cast<float>( i ) );
			REQUIRE( data[i] == static_cast<float>( i ) );
		}
	}

	SECTION( "Iterators/range access" )
	{
		std::vector<float> data( 16 );
		IHTANDAudioChannel<float> channel( data.data( ), 16 );
		for( size_t i = 0; i < 16; ++i )
		{
			data[i] = static_cast<float>( i );
		}
		for( auto& sample: channel )
		{
			sample *= 2.0f;
		}
		for( size_t i = 0; i < 16; ++i )
		{
			REQUIRE( channel[i] == static_cast<float>( i ) * 2.0f );
			REQUIRE( data[i] == static_cast<float>( i ) * 2.0f );
		}
	}
}

TEST_CASE( "IHTA_DSP::IHTANDAudioView/slice_dim", "[Required][IHTANDAudioView]" )
{
	SECTION( "Exceptions" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		REQUIRE_THROWS_AS( audio_view.slice_dim( 2, 0 ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.slice_dim( 3, 0 ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.slice_dim( 0, 2 ), std::out_of_range );

		IHTANDAudioView<float> audio_view_1d( data.get( ), { 16 } );
		REQUIRE_THROWS_AS( audio_view_1d.slice_dim( 0, 0 ), std::runtime_error );
	}

	SECTION( "Slicing Correct" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		auto slice0 = audio_view.slice_dim( 0, 1 );
		REQUIRE( slice0.n_channels( ) == 3 );
		REQUIRE( slice0.n_samples( ) == 16 );
		REQUIRE( slice0.data_size( ) == 48 );
		REQUIRE_THAT( slice0.shape( ), Catch::Matchers::Equals( std::vector<size_t> { 3, 16 } ) );
		REQUIRE_THAT( slice0.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 16, 1 } ) );

		auto slice1 = audio_view.slice_dim( 1, 2 );
		REQUIRE( slice1.n_channels( ) == 2 );
		REQUIRE( slice1.n_samples( ) == 16 );
		REQUIRE( slice1.data_size( ) == 32 );
		REQUIRE_THAT( slice1.shape( ), Catch::Matchers::Equals( std::vector<size_t> { 2, 16 } ) );
		REQUIRE_THAT( slice1.strides( ), Catch::Matchers::Equals( std::vector<size_t> { 48, 1 } ) );
	}

	SECTION( "Slicing correct, data access" )
	{
		std::vector<float> data( 16 * 2 * 3 );
		for( size_t i = 0; i < data.size( ); ++i )
		{
			data[i] = static_cast<float>( i );
		}
		IHTANDAudioView<float> audio_view( data.data( ), { 2, 3, 16 } );

		auto slice0 = audio_view.slice_dim( 0, 1 );
		REQUIRE( slice0.data( ) == data.data( ) + 48 ); // 1 * stride[0] = 1 * 48 = 48
		REQUIRE( slice0.data( )[0] == 48.0f );
		REQUIRE( slice0.data( )[47] == 95.0f );

		auto slice1 = audio_view.slice_dim( 1, 2 );
		REQUIRE( slice1.data( ) == data.data( ) + 32 ); // 2 * stride[1] = 2 * 16 = 32
		REQUIRE( slice1.data( )[0] == 32.0f );
		REQUIRE( slice1.data( )[31] == 63.0f );

		// test that we can modify data through the slice
		slice1.data( )[0] = -1.0f;
		REQUIRE( data[32] == -1.0f );
	}
}

TEST_CASE( "IHTA_DSP::IHTANDAudioView/channel_slice", "[Required][IHTANDAudioView]" )
{
	SECTION( "Exceptions" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0, 3 } ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 2, 0 } ), std::out_of_range );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0, 0, 0 } ), std::invalid_argument );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0 } ), std::invalid_argument );
		REQUIRE_THROWS_AS( audio_view.channel_slice( { } ), std::invalid_argument );

		IHTANDAudioView<float> audio_view_1d( data.get( ), { 16 } );
		REQUIRE_NOTHROW( audio_view_1d.channel_slice( { } ) );
		REQUIRE_THROWS_AS( audio_view_1d.channel_slice( { 0 } ), std::invalid_argument );
		REQUIRE_THROWS_AS( audio_view_1d.channel_slice( { 1 } ), std::invalid_argument );
	}

	SECTION( "Slicing Correct" )
	{
		auto data = std::make_unique<float[]>( 16 * 2 * 3 );
		IHTANDAudioView<float> audio_view( data.get( ), { 2, 3, 16 } );

		auto slice0 = audio_view.channel_slice( { 1, 2 } );
		REQUIRE( slice0.n_samples( ) == 16 );

		auto slice1 = audio_view.channel_slice( { 0, 0 } );
		REQUIRE( slice1.n_samples( ) == 16 );
	}

	SECTION( "Slicing correct, data access and modification" )
	{
		std::vector<float> data( 16 * 2 );
		for( size_t i = 0; i < data.size( ); ++i )
		{
			data[i] = static_cast<float>( i );
		}
		IHTANDAudioView<float> audio_view( data.data( ), { 2, 16 } );

		auto slice0 = audio_view[{ 0 }];
		REQUIRE( slice0.data( ) == data.data( ) ); // (0 * stride[0]) = (0 * 16) = 0
		REQUIRE( slice0.data( )[0] == 0.0f );
		REQUIRE( slice0.data( )[15] == 15.0f );


		auto slice1 = audio_view[{ 1 }];
		REQUIRE( slice1.data( ) == data.data( ) + 16 ); // (1 * stride[0]) = (1 * 16) = 16
		REQUIRE( slice1.data( )[0] == 16.0f );
		REQUIRE( slice1.data( )[15] == 31.0f );

		// test that we can modify data through the slice
		slice1.data( )[0] = -1.0f;
		REQUIRE( data[16] == -1.0f );
	}
}

TEST_CASE( "IHTA_DSP::IHTANDAudioView/non-contiguous", "[Required][IHTANDAudioView]" )
{
	const size_t n_samples    = 4;
	const size_t channel_jump = 10;
	auto data                 = std::make_unique<float[]>( n_samples * 2 );
	std::vector<float*> carray;
	for( size_t i = 0; i < 6; ++i )
	{
		carray.push_back( data.get( ) + i * n_samples );
	}
	IHTANDAudioView<float, false> audio_view( carray.data( ), std::vector<std::size_t> { 2, n_samples } );

	SECTION( "Constructor with shape" )
	{
		REQUIRE( audio_view.n_channels( ) == 2 );
		REQUIRE( audio_view.n_samples( ) == n_samples );
		REQUIRE( audio_view.data_size( ) == n_samples * 2 );
		const auto shape = audio_view.shape( );
		REQUIRE( shape.size( ) == 2 );
		REQUIRE_THAT( shape, Catch::Matchers::Equals( std::vector<size_t> { 2, n_samples } ) );
		const auto channel_shape = audio_view.channel_shape( );
		REQUIRE( channel_shape.size( ) == 1 );
		REQUIRE_THAT( channel_shape, Catch::Matchers::Equals( std::vector<size_t> { 2 } ) );
	}
	SECTION( "C-array conversion" )
	{
		const auto carray_out = audio_view.to_carray( );
		REQUIRE( carray_out == carray.data( ) );
		REQUIRE_THAT( std::vector<float*>( carray_out, carray_out + 6 ), Catch::Matchers::Equals( carray ) );
	}
	SECTION( "channel_slice exceptions" )
	{
		REQUIRE_THROWS_AS( audio_view.channel_slice( { 0, 1 } ), std::invalid_argument );
		REQUIRE_NOTHROW( audio_view.channel_slice( { 0 } ) );
	}
	SECTION( "channel_slice correct" )
	{
		auto slice0 = audio_view.channel_slice( { 0 } );
		REQUIRE( slice0.n_samples( ) == n_samples );
		REQUIRE( slice0.data( ) == carray[0] );

		auto slice1 = audio_view.channel_slice( { 1 } );
		REQUIRE( slice1.n_samples( ) == n_samples );
		REQUIRE( slice1.data( ) == carray[1] );
	}
	SECTION( "Iterators/range access" )
	{
		size_t channel_index = 0;
		for( auto& channel: audio_view )
		{
			REQUIRE( channel.n_samples( ) == n_samples );
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				channel[i] = static_cast<float>( channel_index * channel_jump + i );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );

		channel_index = 0;
		for( auto& channel: audio_view )
		{
			for( size_t i = 0; i < channel.n_samples( ); ++i )
			{
				CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
				CHECK( data[channel_index * 4 + i] == static_cast<float>( channel_index * channel_jump + i ) );
			}
			++channel_index;
		}
		REQUIRE( channel_index == audio_view.n_channels( ) );
	}
}

TEST_CASE( "IHTA_DSP::IHTANDAudioView/make_noncont_ndaudio_view", "[Required][IHTANDAudioView]" )
{
	const size_t n_samples    = 4;
	const size_t channel_jump = 10;
	const size_t n_channels   = 3;

	std::unique_ptr<IHTANDAudioView<float, false>> audio_view_ptr;

	SECTION( "From std::vector<std::vector<T>>" )
	{
		std::vector<std::vector<float>> channel_data( n_channels, std::vector<float>( n_samples ) );
		for( size_t ch = 0; ch < n_channels; ++ch )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				channel_data[ch][i] = static_cast<float>( ch * channel_jump + i );
			}
		}
		audio_view_ptr = std::make_unique<IHTANDAudioView<float, false>>( make_noncont_ndaudio_view( channel_data ) );
	}

	SECTION( "From std::vector<std::valarray<T>>" )
	{
		std::vector<std::valarray<float>> channel_data( n_channels, std::valarray<float>( n_samples ) );
		for( size_t ch = 0; ch < n_channels; ++ch )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				channel_data[ch][i] = static_cast<float>( ch * channel_jump + i );
			}
		}
		audio_view_ptr = std::make_unique<IHTANDAudioView<float, false>>( make_noncont_ndaudio_view( channel_data ) );
	}

	const auto& audio_view = *audio_view_ptr;

	REQUIRE( audio_view.n_channels( ) == n_channels );
	REQUIRE( audio_view.n_samples( ) == n_samples );
	REQUIRE( audio_view.data_size( ) == n_channels * n_samples );
	REQUIRE_THAT( audio_view.shape( ), Catch::Matchers::Equals( std::vector<size_t> { n_channels, n_samples } ) );

	size_t channel_index = 0;
	for( auto& channel: audio_view )
	{
		REQUIRE( channel.n_samples( ) == n_samples );
		for( size_t i = 0; i < channel.n_samples( ); ++i )
		{
			CHECK( channel[i] == static_cast<float>( channel_index * channel_jump + i ) );
		}
		++channel_index;
	}
	REQUIRE( channel_index == audio_view.n_channels( ) );
}
