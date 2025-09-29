/**
 * \file configs.hpp
 * \brief Automatically generated using poly-scribe-code-gen.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright (c) 2025-present Pascal Palenda
 * Distributed under the Apache License 2.0 licence.
 */

#pragma once

#include <poly-scribe/poly-scribe.hpp>

// NOLINTBEGIN

namespace IHTA::DSP {

    // Forward declarations
    struct SpatializationConfigBase;
    struct AmbisonicsConfig;
    struct PassthroughConfig;

    enum class AmbisonicsNormConvention {
        N3D,
        SN3D
    };


    using SpatializationConfigBase_t = rfl::TaggedUnion<"type", SpatializationConfigBase, AmbisonicsConfig, PassthroughConfig>;

    struct SpatializationConfigBase {
    };

    struct AmbisonicsConfig {
        // Inherited from SpatializationConfigBase
        unsigned long order;
        std::optional<AmbisonicsNormConvention> norm_convention;
    };

    struct PassthroughConfig {
        // Inherited from SpatializationConfigBase
    };

}  // namespace IHTA::DSP

// NOLINTEND