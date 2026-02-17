#include "IHTA/DSP/ihta_processor.hpp"

#include <catch2/catch_test_macros.hpp>
#include <ranges>

using namespace IHTA::DSP;

struct DummyProcessor : public ProcessorInterface<float>
{
	void process_impl( const NdAudioView<float>& t_input, NdAudioView<float>& t_output ) override
	{
		if( t_input.n_channels( ) != t_output.n_channels( ) || t_input.n_samples( ) != t_output.n_samples( ) )
		{
			throw std::invalid_argument( "Input and output shapes do not match." );
		}

		for( size_t ch = 0; ch < t_input.n_channels( ); ++ch )
		{
			auto input_channel  = t_input[ch];
			auto output_channel = t_output[ch];
			for( size_t n = 0; n < t_input.n_samples( ); ++n )
			{
				output_channel.data( )[n] = input_channel.data( )[n] * 2.0f; // Simple operation: double the input
			}
		}
	}

	void prepare( float /* t_sample_rate */, size_t /* t_samples_per_block */ ) override {}

	const std::vector<int> input_channel_shape( ) const override { return m_input_shape; }

	const std::vector<int> output_channel_shape( ) const override { return m_output_shape; }

	std::vector<int> m_input_shape { 2, 3 };
	std::vector<int> m_output_shape { 2, 3 };
};

TEST_CASE( "IHTA_DSP::ProcessorInterface/process-overloads", "[Required][ProcessorInterface]" )
{
	DummyProcessor processor;

	const size_t n_samples = 4;

	const std::vector<int> input_channel_shape_int = processor.input_channel_shape( );
	std::vector<std::size_t> input_channel_shape;
	input_channel_shape.reserve( processor.input_channel_shape( ).size( ) );
	std::ranges::transform( input_channel_shape_int, std::back_inserter( input_channel_shape ), []( int v ) { return static_cast<size_t>( v ); } );
	const size_t expected_num_elements = std::accumulate( input_channel_shape.begin( ), input_channel_shape.end( ), size_t( 1 ), std::multiplies<size_t>( ) );

	SECTION( "NdAudioView" )
	{
		NdAudio<float> input_audio( n_samples, input_channel_shape );
		NdAudio<float> output_audio( n_samples, input_channel_shape );

		// Fill input with test data
		size_t val = 0;
		for( auto& channel: input_audio )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( val++ );
			}
		}

		processor.process( input_audio.view( ), output_audio.view( ) );

		// Verify output
		val = 0;
		for( auto& channel: output_audio )
		{
			for( auto& sample: channel )
			{
				REQUIRE( sample == static_cast<float>( val++ * 2 ) );
			}
		}

		// In-place processing
		processor.process( output_audio.view( ) );
		val = 0;
		for( auto& channel: output_audio )
		{
			for( auto& sample: channel )
			{
				REQUIRE( sample == static_cast<float>( val++ * 4 ) );
			}
		}
	}

	SECTION( "Contiguous raw pointers" )
	{
		std::vector<float> input_data( expected_num_elements * n_samples );
		auto data_shape = std::vector<size_t>( input_channel_shape );
		data_shape.push_back( n_samples );

		size_t val = 0;
		for( auto& v: input_data )
		{
			v = static_cast<float>( val++ );
		}
		std::vector<float> output_data( expected_num_elements * n_samples, 0.0f );

		processor.process( input_data.data( ), data_shape, output_data.data( ), data_shape );

		// Verify output
		val = 0;
		for( const auto& v: output_data )
		{
			REQUIRE( v == static_cast<float>( val++ * 2 ) );
		}

		// In-place processing
		processor.process( output_data.data( ), data_shape );
		val = 0;
		for( const auto& v: output_data )
		{
			REQUIRE( v == static_cast<float>( val++ * 4 ) );
		}
	}

	SECTION( "Nd raw pointers" )
	{
		NdAudio<float> input_audio( n_samples, input_channel_shape );
		NdAudio<float> output_audio( n_samples, input_channel_shape );

		// Fill input with test data
		size_t val = 0;
		for( auto& channel: input_audio )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( val++ );
			}
		}
		auto input_ptr  = input_audio.to_carray( );
		auto output_ptr = output_audio.to_carray( );

		processor.process( const_cast<const float**>( input_ptr.get( ) ), input_audio.shape( ), output_ptr.get( ), output_audio.shape( ) );

		// Verify output
		val = 0;
		for( auto& channel: output_audio )
		{
			for( auto& sample: channel )
			{
				REQUIRE( sample == static_cast<float>( val++ * 2 ) );
			}
		}

		// In-place processing
		processor.process( output_audio.view( ) );
		val = 0;
		for( auto& channel: output_audio )
		{
			for( auto& sample: channel )
			{
				REQUIRE( sample == static_cast<float>( val++ * 4 ) );
			}
		}
	}

	SECTION( "std::vector" )
	{
		std::vector<float> input_data( expected_num_elements * n_samples );
		size_t val = 0;
		for( auto& v: input_data )
		{
			v = static_cast<float>( val++ );
		}
		std::vector<float> output_data( expected_num_elements * n_samples, 0.0f );

		processor.process( input_data, output_data );

		// Verify output
		val = 0;
		for( const auto& v: output_data )
		{
			REQUIRE( v == static_cast<float>( val++ * 2 ) );
		}

		// In-place processing
		processor.process( output_data );
		val = 0;
		for( const auto& v: output_data )
		{
			REQUIRE( v == static_cast<float>( val++ * 4 ) );
		}
	}

	SECTION( "std::vector<std::vector>" )
	{
		std::vector<std::vector<float>> input_data( expected_num_elements, std::vector<float>( n_samples ) );
		size_t val = 0;
		for( auto& channel: input_data )
		{
			for( auto& sample: channel )
			{
				sample = static_cast<float>( val++ );
			}
		}
		std::vector<std::vector<float>> output_data( expected_num_elements, std::vector<float>( n_samples, 0.0f ) );

		processor.process( input_data, output_data );

		// Verify output
		val = 0;
		for( const auto& channel: output_data )
		{
			for( const auto& sample: channel )
			{
				REQUIRE( sample == static_cast<float>( val++ * 2 ) );
			}
		}

		// In-place processing
		processor.process( output_data );
		val = 0;
		for( const auto& channel: output_data )
		{
			for( const auto& sample: channel )
			{
				REQUIRE( sample == static_cast<float>( val++ * 4 ) );
			}
		}
	}

	SECTION( "std::vector<std::valarray>" )
	{
		std::vector<std::valarray<float>> input_data( expected_num_elements, std::valarray<float>( n_samples ) );
		size_t val = 0;
		for( auto& channel: input_data )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				channel[i] = static_cast<float>( val++ );
			}
		}
		std::vector<std::valarray<float>> output_data( expected_num_elements, std::valarray<float>( n_samples ) );

		processor.process( input_data, output_data );

		// Verify output
		val = 0;
		for( const auto& channel: output_data )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				REQUIRE( channel[i] == static_cast<float>( val++ * 2 ) );
			}
		}

		// In-place processing
		processor.process( output_data );
		val = 0;
		for( const auto& channel: output_data )
		{
			for( size_t i = 0; i < n_samples; ++i )
			{
				REQUIRE( channel[i] == static_cast<float>( val++ * 4 ) );
			}
		}
	}
}