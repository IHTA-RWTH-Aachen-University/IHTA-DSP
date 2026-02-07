import pyfar as pf
import numpy as np


def format_to_cpp_complex_array(arr):
    cpp_array = "std::valarray<std::complex<float>> desired_values = {\n"
    for value in arr.T:
        cpp_array += f"    {{ {np.real(value[0])}, {np.imag(value[0])} }},\n"
    cpp_array += "};"
    print(cpp_array)
    print("\n")


# Short spectrum
short_mag = pf.Signal([1, 0.9, 0.8, 0.7], domain="freq", sampling_rate=44100)
short_min_phase = pf.dsp.minimum_phase(short_mag, truncate=False)
print("Short spectrum minimum-phase complex frequency spectrum:")
format_to_cpp_complex_array(short_min_phase.freq)

# Medium spectrum odd
medium_odd_mag = pf.Signal(
    [
        1.00000000e00,
        6.78977847e-01,
        6.67141199e-01,
        6.58554971e-01,
        6.48161650e-01,
        6.35430813e-01,
        6.20356381e-01,
        6.03067517e-01,
        5.83750367e-01,
        5.62623262e-01,
        5.39925158e-01,
        5.15908539e-01,
        4.90833044e-01,
        4.64960396e-01,
        4.64960396e-01,
        4.64960396e-01,
        4.64960396e-01,
    ],
    domain="freq",
    sampling_rate=44100,
)
medium_odd_min_phase = pf.dsp.minimum_phase(medium_odd_mag, truncate=False)
print("Medium spectrum odd minimum-phase complex frequency spectrum:")
format_to_cpp_complex_array(medium_odd_min_phase.freq)

# Medium spectrum even
medium_even_mag = pf.Signal(
    [
        1.00000000e00,
        6.78977847e-01,
        6.67141199e-01,
        6.58554971e-01,
        6.48161650e-01,
        6.35430813e-01,
        6.20356381e-01,
        6.03067517e-01,
        5.83750367e-01,
        5.62623262e-01,
        5.39925158e-01,
        5.15908539e-01,
        4.90833044e-01,
        4.64960396e-01,
        4.64960396e-01,
        4.64960396e-01,
        4.64960396e-01,
        4.64960396e-01,
    ],
    domain="freq",
    sampling_rate=44100,
)
medium_even_min_phase = pf.dsp.minimum_phase(medium_even_mag, truncate=False)
print("Medium spectrum even minimum-phase complex frequency spectrum:")
format_to_cpp_complex_array(medium_even_min_phase.freq)

# Long spectrum
long_mag = pf.Signal(
    [
        1.00000000e00,
        6.78977847e-01,
        6.67141199e-01,
        6.58554971e-01,
        6.48161650e-01,
        6.35430813e-01,
        6.20356381e-01,
        6.03067517e-01,
        5.83750367e-01,
        5.62623262e-01,
        5.39925158e-01,
        5.15908539e-01,
        4.90833044e-01,
        4.64960396e-01,
        4.38549578e-01,
        4.11852419e-01,
        3.85109723e-01,
        3.58547807e-01,
        3.32375735e-01,
        3.06782812e-01,
        2.81937093e-01,
        2.57983983e-01,
        2.35045880e-01,
        2.13221923e-01,
        1.92588478e-01,
        1.73200056e-01,
        1.55090421e-01,
        1.38274193e-01,
        1.22748591e-01,
        1.08495340e-01,
        9.54827294e-02,
        8.36676881e-02,
        7.29978159e-02,
        6.34134114e-02,
        5.48493564e-02,
        4.72368710e-02,
        4.05051149e-02,
        3.45826112e-02,
        2.93984748e-02,
        2.48834733e-02,
        2.09708642e-02,
        1.75970886e-02,
        1.47022717e-02,
        1.22305844e-02,
        1.01304585e-02,
        8.35468620e-03,
        6.86041405e-03,
        5.60905412e-03,
        4.56612790e-03,
        3.70105612e-03,
        2.98691192e-03,
        2.40014936e-03,
        1.92031846e-03,
        1.52977440e-03,
        1.21339061e-03,
        9.58281336e-04,
        7.53536937e-04,
        5.89977193e-04,
        4.59922856e-04,
        3.56988225e-04,
        2.75893806e-04,
        2.12299579e-04,
        1.62658005e-04,
        1.24085462e-04,
    ],
    domain="freq",
    sampling_rate=44100,
)
long_min_phase = pf.dsp.minimum_phase(long_mag, truncate=False)
print("Long spectrum minimum-phase complex frequency spectrum:")
format_to_cpp_complex_array(long_min_phase.freq)
