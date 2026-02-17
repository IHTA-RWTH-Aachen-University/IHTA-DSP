dictionary SpatializationConfigBase 
{
};

enum AmbisonicsNormConvention
{
    "N3D",
    "SN3D"
};

dictionary AmbisonicsConfig : SpatializationConfigBase
{
    required unsigned long order;
    AmbisonicsNormConvention norm_convention;
};

dictionary PassthroughConfig : SpatializationConfigBase
{
};